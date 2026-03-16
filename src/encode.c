#include "encode.h"

/* ── R-type ──────────────────────────────────────────────
 * [31:25]=funct7 [24:20]=rs2 [19:15]=rs1 [14:12]=funct3
 * [11:7]=rd [6:0]=opcode
 */
uint32_t encode_r(unsigned opcode, unsigned funct3, unsigned funct7,
                  unsigned rd, unsigned rs1, unsigned rs2) {
    return ((funct7 & 0x7F) << 25) |
           ((rs2    & 0x1F) << 20) |
           ((rs1    & 0x1F) << 15) |
           ((funct3 & 0x07) << 12) |
           ((rd     & 0x1F) <<  7) |
           (opcode  & 0x7F);
}

/* ── I-type ──────────────────────────────────────────────
 * [31:20]=imm[11:0] [19:15]=rs1 [14:12]=funct3
 * [11:7]=rd [6:0]=opcode
 *
 * Special case: slli/srli/srai embed funct7 in imm[11:5].
 */
uint32_t encode_i(unsigned opcode, unsigned funct3,
                  unsigned rd, unsigned rs1, int imm) {
    uint32_t imm12 = (uint32_t)(imm & 0xFFF);
    return (imm12          << 20) |
           ((rs1  & 0x1F)  << 15) |
           ((funct3 & 0x07)<< 12) |
           ((rd   & 0x1F)  <<  7) |
           (opcode & 0x7F);
}

/* ── S-type ──────────────────────────────────────────────
 * [31:25]=imm[11:5] [24:20]=rs2 [19:15]=rs1 [14:12]=funct3
 * [11:7]=imm[4:0] [6:0]=opcode
 */
uint32_t encode_s(unsigned opcode, unsigned funct3,
                  unsigned rs1, unsigned rs2, int imm) {
    uint32_t u = (uint32_t)(imm & 0xFFF);
    return (((u >> 5) & 0x7F) << 25) |
           ((rs2 & 0x1F)      << 20) |
           ((rs1 & 0x1F)      << 15) |
           ((funct3 & 0x07)   << 12) |
           ((u & 0x1F)        <<  7) |
           (opcode & 0x7F);
}

/* ── B-type ──────────────────────────────────────────────
 * imm is a signed byte offset (multiple of 2).
 * Bit layout: [31]=imm[12] [30:25]=imm[10:5] [11:8]=imm[4:1]
 *             [7]=imm[11]  [6:0]=opcode
 */
uint32_t encode_b(unsigned opcode, unsigned funct3,
                  unsigned rs1, unsigned rs2, int imm) {
    uint32_t u = (uint32_t)(imm & 0x1FFE); /* keep bits [12:1] */
    uint32_t b12  = (u >> 12) & 0x1;
    uint32_t b11  = (u >> 11) & 0x1;
    uint32_t b10_5 = (u >>  5) & 0x3F;
    uint32_t b4_1  = (u >>  1) & 0xF;

    return (b12         << 31) |
           (b10_5       << 25) |
           ((rs2 & 0x1F)<< 20) |
           ((rs1 & 0x1F)<< 15) |
           ((funct3 & 0x7)<<12) |
           (b4_1        <<  8) |
           (b11         <<  7) |
           (opcode & 0x7F);
}

/* ── U-type ──────────────────────────────────────────────
 * [31:12]=imm[31:12] [11:7]=rd [6:0]=opcode
 * imm is the 20-bit upper immediate (already shifted if needed).
 */
uint32_t encode_u(unsigned opcode, unsigned rd, int imm) {
    uint32_t u20 = (uint32_t)(imm & 0xFFFFF);
    return (u20       << 12) |
           ((rd & 0x1F) <<  7) |
           (opcode & 0x7F);
}

/* ── J-type ──────────────────────────────────────────────
 * imm is a signed byte offset (multiple of 2).
 * Bit layout: [31]=imm[20] [30:21]=imm[10:1] [20]=imm[11]
 *             [19:12]=imm[19:12] [11:7]=rd [6:0]=opcode
 */
uint32_t encode_j(unsigned opcode, unsigned rd, int imm) {
    uint32_t u = (uint32_t)(imm & 0x1FFFFE); /* keep bits [20:1] */
    uint32_t j20   = (u >> 20) & 0x1;
    uint32_t j19_12= (u >> 12) & 0xFF;
    uint32_t j11   = (u >> 11) & 0x1;
    uint32_t j10_1 = (u >>  1) & 0x3FF;

    return (j20     << 31) |
           (j10_1   << 21) |
           (j11     << 20) |
           (j19_12  << 12) |
           ((rd & 0x1F) << 7) |
           (opcode & 0x7F);
}
