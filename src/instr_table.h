#ifndef INSTR_TABLE_H
#define INSTR_TABLE_H

/* Instruction format types */
typedef enum {
    FMT_R,
    FMT_I,
    FMT_S,
    FMT_B,
    FMT_U,
    FMT_J
} InstrFormat;

/*
 * InstrSpec: specification of one RISC-V instruction.
 *   name   – mnemonic string
 *   fmt    – instruction format
 *   opcode – 7-bit opcode
 *   funct3 – 3-bit funct3 (unused for U/J types)
 *   funct7 – 7-bit funct7 (only for R-type; 0 otherwise)
 */
typedef struct {
    const char  *name;
    InstrFormat  fmt;
    unsigned int opcode;
    unsigned int funct3;
    unsigned int funct7;
} InstrSpec;

/*
 * instr_lookup: find an InstrSpec by mnemonic name.
 * Returns a pointer to the matching entry, or NULL if not found.
 */
const InstrSpec *instr_lookup(const char *name);

#endif /* INSTR_TABLE_H */
