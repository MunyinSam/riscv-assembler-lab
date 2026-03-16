#include <stdio.h>
#include <string.h>
#include "../src/instr_table.h"

static int passed = 0, failed = 0;

static void check_spec(const char *name, InstrFormat fmt,
                        unsigned opcode, unsigned funct3, unsigned funct7) {
    const InstrSpec *sp = instr_lookup(name);
    if (!sp) {
        printf("  FAIL  instr_lookup(\"%s\"): not found\n", name);
        failed++; return;
    }
    int ok = (sp->fmt == fmt && sp->opcode == opcode &&
              sp->funct3 == funct3 && sp->funct7 == funct7);
    if (ok) {
        printf("  PASS  %-6s opcode=0x%02X funct3=%u funct7=0x%02X\n",
               name, opcode, funct3, funct7);
        passed++;
    } else {
        printf("  FAIL  %-6s: got fmt=%d op=0x%02X f3=%u f7=0x%02X, "
               "expected fmt=%d op=0x%02X f3=%u f7=0x%02X\n",
               name, sp->fmt, sp->opcode, sp->funct3, sp->funct7,
               fmt, opcode, funct3, funct7);
        failed++;
    }
}

int main(void) {
    printf("=== test_instr_table ===\n");

    /* R-type */
    check_spec("add",  FMT_R, 0x33, 0, 0x00);
    check_spec("sub",  FMT_R, 0x33, 0, 0x20);
    check_spec("and",  FMT_R, 0x33, 7, 0x00);
    check_spec("or",   FMT_R, 0x33, 6, 0x00);
    check_spec("xor",  FMT_R, 0x33, 4, 0x00);
    check_spec("sll",  FMT_R, 0x33, 1, 0x00);
    check_spec("srl",  FMT_R, 0x33, 5, 0x00);
    check_spec("sra",  FMT_R, 0x33, 5, 0x20);
    check_spec("slt",  FMT_R, 0x33, 2, 0x00);
    check_spec("sltu", FMT_R, 0x33, 3, 0x00);

    /* I-type arithmetic */
    check_spec("addi",  FMT_I, 0x13, 0, 0);
    check_spec("andi",  FMT_I, 0x13, 7, 0);
    check_spec("ori",   FMT_I, 0x13, 6, 0);
    check_spec("xori",  FMT_I, 0x13, 4, 0);
    check_spec("slti",  FMT_I, 0x13, 2, 0);
    check_spec("sltiu", FMT_I, 0x13, 3, 0);
    check_spec("slli",  FMT_I, 0x13, 1, 0x00);
    check_spec("srli",  FMT_I, 0x13, 5, 0x00);
    check_spec("srai",  FMT_I, 0x13, 5, 0x20);

    /* Loads */
    check_spec("lb",  FMT_I, 0x03, 0, 0);
    check_spec("lh",  FMT_I, 0x03, 1, 0);
    check_spec("lw",  FMT_I, 0x03, 2, 0);
    check_spec("lbu", FMT_I, 0x03, 4, 0);
    check_spec("lhu", FMT_I, 0x03, 5, 0);

    /* jalr */
    check_spec("jalr", FMT_I, 0x67, 0, 0);

    /* Stores */
    check_spec("sb", FMT_S, 0x23, 0, 0);
    check_spec("sh", FMT_S, 0x23, 1, 0);
    check_spec("sw", FMT_S, 0x23, 2, 0);

    /* Branches */
    check_spec("beq",  FMT_B, 0x63, 0, 0);
    check_spec("bne",  FMT_B, 0x63, 1, 0);
    check_spec("blt",  FMT_B, 0x63, 4, 0);
    check_spec("bge",  FMT_B, 0x63, 5, 0);
    check_spec("bltu", FMT_B, 0x63, 6, 0);
    check_spec("bgeu", FMT_B, 0x63, 7, 0);

    /* U / J */
    check_spec("lui",   FMT_U, 0x37, 0, 0);
    check_spec("auipc", FMT_U, 0x17, 0, 0);
    check_spec("jal",   FMT_J, 0x6F, 0, 0);

    /* Unknown */
    const InstrSpec *sp = instr_lookup("nop_fake");
    if (!sp) { printf("  PASS  unknown mnemonic returns NULL\n"); passed++; }
    else      { printf("  FAIL  unknown mnemonic did not return NULL\n"); failed++; }

    printf("\nResults: %d passed, %d failed\n", passed, failed);
    return failed ? 1 : 0;
}
