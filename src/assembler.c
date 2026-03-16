#include "assembler.h"
#include "parser.h"
#include "registers.h"
#include "instr_table.h"
#include "symbols.h"
#include "encode.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#define MAX_LINES 4096
#define LINE_BUF  512

/* ── helpers ───────────────────────────────────────────────────────────── */

/* Parse an integer immediate that may be decimal or 0x hex. */
static int parse_imm(const char *s, int *out) {
    char *end;
    long v = strtol(s, &end, 0);
    if (end == s || *end != '\0') return 0;
    *out = (int)v;
    return 1;
}

/* Encode one parsed instruction at the given PC, using the symbol table. */
static int encode_instruction(const ParsedLine *pl, unsigned int pc,
                               const SymbolTable *sym, uint32_t *word) {
    const InstrSpec *spec = instr_lookup(pl->mnemonic);
    if (!spec) {
        fprintf(stderr, "Error: unknown mnemonic '%s'\n", pl->mnemonic);
        return 0;
    }

    int rd, rs1, rs2, imm;

    switch (spec->fmt) {

    /* ── R-type: rd, rs1, rs2 ── */
    case FMT_R:
        if (pl->num_operands < 3) goto bad_ops;
        rd  = parse_register(pl->operands[0]);
        rs1 = parse_register(pl->operands[1]);
        rs2 = parse_register(pl->operands[2]);
        if (rd < 0 || rs1 < 0 || rs2 < 0) goto bad_reg;
        *word = encode_r(spec->opcode, spec->funct3, spec->funct7,
                         (unsigned)rd, (unsigned)rs1, (unsigned)rs2);
        break;

    /* ── I-type: rd, rs1, imm  (loads: rd, imm(rs1)) ── */
    case FMT_I:
        if (pl->num_operands < 3) goto bad_ops;
        rd  = parse_register(pl->operands[0]);
        if (rd < 0) goto bad_reg;

        /* Load instructions: operand[1] is the offset, operand[2] is base.
         * The parser already splits "imm(rs1)" into ["imm","rs1"] because
         * '(' and ')' are delimiters. */
        rs1 = parse_register(pl->operands[2][0] ? pl->operands[2]
                                                 : pl->operands[1]);
        if (rs1 < 0) {
            rs1 = parse_register(pl->operands[1]);
            if (rs1 < 0) goto bad_reg;
            if (!parse_imm(pl->operands[2][0] ? pl->operands[2] : "0", &imm)) goto bad_imm;
        } else {
            if (!parse_imm(pl->operands[1], &imm)) goto bad_imm;
        }

        /* slli / srli / srai: encode funct7 into upper bits of imm */
        if (spec->funct7 != 0) {
            /* imm holds the shamt (5 bits); pack funct7 above it */
            imm = (int)(((unsigned)spec->funct7 << 5) | ((unsigned)imm & 0x1F));
        }

        *word = encode_i(spec->opcode, spec->funct3,
                         (unsigned)rd, (unsigned)rs1, imm);
        break;

    /* ── S-type: rs2, imm(rs1) ── */
    case FMT_S:
        if (pl->num_operands < 3) goto bad_ops;
        rs2 = parse_register(pl->operands[0]);
        /* Parser splits "imm(rs1)" into two tokens */
        if (!parse_imm(pl->operands[1], &imm)) goto bad_imm;
        rs1 = parse_register(pl->operands[2]);
        if (rs2 < 0 || rs1 < 0) goto bad_reg;
        *word = encode_s(spec->opcode, spec->funct3,
                         (unsigned)rs1, (unsigned)rs2, imm);
        break;

    /* ── B-type: rs1, rs2, label_or_imm ── */
    case FMT_B:
        if (pl->num_operands < 3) goto bad_ops;
        rs1 = parse_register(pl->operands[0]);
        rs2 = parse_register(pl->operands[1]);
        if (rs1 < 0 || rs2 < 0) goto bad_reg;
        {
            const char *target = pl->operands[2];
            if (!parse_imm(target, &imm)) {
                int addr = symbols_find(sym, target);
                if (addr < 0) {
                    fprintf(stderr, "Error: undefined label '%s'\n", target);
                    return 0;
                }
                imm = addr - (int)pc;
            }
        }
        *word = encode_b(spec->opcode, spec->funct3,
                         (unsigned)rs1, (unsigned)rs2, imm);
        break;

    /* ── U-type: rd, imm ── */
    case FMT_U:
        if (pl->num_operands < 2) goto bad_ops;
        rd = parse_register(pl->operands[0]);
        if (rd < 0) goto bad_reg;
        if (!parse_imm(pl->operands[1], &imm)) goto bad_imm;
        *word = encode_u(spec->opcode, (unsigned)rd, imm);
        break;

    /* ── J-type (jal): rd, label_or_imm ── */
    case FMT_J:
        if (pl->num_operands < 2) goto bad_ops;
        rd = parse_register(pl->operands[0]);
        if (rd < 0) goto bad_reg;
        {
            const char *target = pl->operands[1];
            if (!parse_imm(target, &imm)) {
                int addr = symbols_find(sym, target);
                if (addr < 0) {
                    fprintf(stderr, "Error: undefined label '%s'\n", target);
                    return 0;
                }
                imm = addr - (int)pc;
            }
        }
        *word = encode_j(spec->opcode, (unsigned)rd, imm);
        break;

    default:
        fprintf(stderr, "Error: unhandled format for '%s'\n", pl->mnemonic);
        return 0;
    }

    return 1;

bad_ops:
    fprintf(stderr, "Error: wrong number of operands for '%s'\n", pl->mnemonic);
    return 0;
bad_reg:
    fprintf(stderr, "Error: invalid register in '%s'\n", pl->mnemonic);
    return 0;
bad_imm:
    fprintf(stderr, "Error: invalid immediate in '%s'\n", pl->mnemonic);
    return 0;
}

/* ── Public API ─────────────────────────────────────────────────────────── */

int assemble_file(const char *input_path, const char *output_path) {
    /* Read all lines from source */
    FILE *fin = fopen(input_path, "r");
    if (!fin) {
        fprintf(stderr, "Error: cannot open '%s': %s\n",
                input_path, strerror(errno));
        return 1;
    }

    char lines[MAX_LINES][LINE_BUF];
    int  num_lines = 0;
    while (num_lines < MAX_LINES &&
           fgets(lines[num_lines], LINE_BUF, fin)) {
        num_lines++;
    }
    fclose(fin);

    /* ── PASS 1: collect labels ── */
    SymbolTable sym;
    symbols_init(&sym);
    unsigned int pc = 0;

    for (int i = 0; i < num_lines; i++) {
        ParsedLine pl;
        if (!parse_line(lines[i], &pl)) continue;

        /* Record label at current PC */
        if (pl.label[0] != '\0') {
            if (symbols_add(&sym, pl.label, pc) < 0) return 1;
        }

        /* Only advance PC if there is an actual instruction */
        if (pl.mnemonic[0] != '\0') pc += 4;
    }

    /* ── PASS 2: encode instructions ── */
    FILE *fout = fopen(output_path, "w");
    if (!fout) {
        fprintf(stderr, "Error: cannot write '%s': %s\n",
                output_path, strerror(errno));
        return 1;
    }

    pc = 0;
    int errors = 0;
    for (int i = 0; i < num_lines; i++) {
        ParsedLine pl;
        if (!parse_line(lines[i], &pl)) continue;
        if (pl.mnemonic[0] == '\0') continue; /* label-only line */

        uint32_t word = 0;
        if (!encode_instruction(&pl, pc, &sym, &word)) {
            fprintf(stderr, "  (at line %d: %s)\n", i + 1, lines[i]);
            errors++;
        } else {
            fprintf(fout, "0x%08X\n", word);
        }
        pc += 4;
    }

    fclose(fout);
    return errors ? 1 : 0;
}
