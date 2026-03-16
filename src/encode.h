#ifndef ENCODE_H
#define ENCODE_H

#include <stdint.h>

/*
 * Encoding functions: each returns a 32-bit machine instruction word.
 * All field values must already be resolved (register numbers, offsets, etc.).
 */

/* R-type: add, sub, and, or, xor, sll, srl, sra, slt, sltu */
uint32_t encode_r(unsigned opcode, unsigned funct3, unsigned funct7,
                  unsigned rd, unsigned rs1, unsigned rs2);

/* I-type: addi, andi, ori, xori, slti, sltiu, lw, lb, lbu, lh, lhu, jalr */
uint32_t encode_i(unsigned opcode, unsigned funct3,
                  unsigned rd, unsigned rs1, int imm);

/* S-type: sw, sh, sb */
uint32_t encode_s(unsigned opcode, unsigned funct3,
                  unsigned rs1, unsigned rs2, int imm);

/* B-type: beq, bne, blt, bge, bltu, bgeu */
uint32_t encode_b(unsigned opcode, unsigned funct3,
                  unsigned rs1, unsigned rs2, int imm);

/* U-type: lui, auipc */
uint32_t encode_u(unsigned opcode, unsigned rd, int imm);

/* J-type: jal */
uint32_t encode_j(unsigned opcode, unsigned rd, int imm);

#endif /* ENCODE_H */
