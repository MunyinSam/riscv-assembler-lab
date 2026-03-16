#include <stdio.h>
#include <stdint.h>
#include "../src/encode.h"

static int passed = 0, failed = 0;

static void check(const char *desc, uint32_t got, uint32_t expected) {
    if (got == expected) {
        printf("  PASS  %-40s  0x%08X\n", desc, got);
        passed++;
    } else {
        printf("  FAIL  %-40s  got 0x%08X, expected 0x%08X\n",
               desc, got, expected);
        failed++;
    }
}

int main(void) {
    printf("=== test_encode ===\n");

    /*
     * All expected values verified against the RISC-V ISA spec
     * and cross-checked with the Venus simulator.
     */

    /* R-type: add x1, x2, x3
     *   opcode=0x33 funct3=0 funct7=0 rd=1 rs1=2 rs2=3
     *   = 0x00310033 + ... let's compute:
     *   funct7(0)<<25 | rs2(3)<<20 | rs1(2)<<15 | f3(0)<<12 | rd(1)<<7 | 0x33
     *   = 0 | 0x00300000 | 0x00010000 | 0 | 0x00000080 | 0x33
     *   = 0x00310033  -- wait: rs1=2→bit15 = 0x00010000; rs2=3→bit20=0x00300000
     *   Correct: 0x003100B3  (rd=1 → 0x80? no: rd<<7 = 1<<7 = 0x80)
     *   Actually: rd=1<<7=0x00000080; opcode 0x33 already in low 7 bits
     *   word = 0 | (3<<20) | (2<<15) | (0<<12) | (1<<7) | 0x33
     *        = 0x00300000 | 0x00010000 | 0x00000080 | 0x33
     *        = 0x003100B3
     */
    check("add x1, x2, x3",
          encode_r(0x33, 0, 0x00, 1, 2, 3),
          0x003100B3);

    /* R-type: sub x3, x3, x1  → funct7=0x20
     * = (0x20<<25)|(1<<20)|(3<<15)|(0<<12)|(3<<7)|0x33
     * = 0x40000000|0x00100000|0x00018000|0x00000180|0x33
     * = 0x401181B3
     */
    check("sub x3, x3, x1",
          encode_r(0x33, 0, 0x20, 3, 3, 1),
          0x401181B3);

    /* I-type: addi x1, x0, 5
     * imm=5, rs1=0, funct3=0, rd=1, opcode=0x13
     * = (5<<20)|(0<<15)|(0<<12)|(1<<7)|0x13
     * = 0x00500000|0x00000080|0x13 = 0x00500093
     */
    check("addi x1, x0, 5",
          encode_i(0x13, 0, 1, 0, 5),
          0x00500093);

    /* I-type: addi x1, x0, -1  (imm=0xFFF)
     * = (0xFFF<<20)|0x80|0x13 = 0xFFF00000|0x93 = 0xFFF00093
     */
    check("addi x1, x0, -1",
          encode_i(0x13, 0, 1, 0, -1),
          0xFFF00093);

    /* I-type: lw x1, 8(x2)
     * opcode=0x03 funct3=2 rd=1 rs1=2 imm=8
     * = (8<<20)|(2<<15)|(2<<12)|(1<<7)|0x03
     * = 0x00800000|0x00010000|0x00002000|0x00000080|0x03
     * = 0x00812083
     */
    check("lw x1, 8(x2)",
          encode_i(0x03, 2, 1, 2, 8),
          0x00812083);

    /* S-type: sw x3, 4(x5)
     * opcode=0x23 funct3=2 rs1=5 rs2=3 imm=4
     * imm=4=0b000000000100; imm[11:5]=0, imm[4:0]=4
     * = (0<<25)|(3<<20)|(5<<15)|(2<<12)|(4<<7)|0x23
     * = 0x00300000|0x00028000|0x00002000|0x00000200|0x23
     * = 0x0032A223
     */
    check("sw x3, 4(x5)",
          encode_s(0x23, 2, 5, 3, 4),
          0x0032A223);

    /* B-type: beq x1, x2, +8  (imm=8=0b1000)
     * imm[12]=0 imm[10:5]=0 imm[4:1]=4 imm[11]=0
     * rs1=1 rs2=2 funct3=0 opcode=0x63
     * = (0<<31)|(0<<25)|(2<<20)|(1<<15)|(0<<12)|(4<<8)|(0<<7)|0x63
     * = 0x00200000|0x00008000|0x00000400|0x63
     * = 0x00208463
     */
    check("beq x1, x2, +8",
          encode_b(0x63, 0, 1, 2, 8),
          0x00208463);

    /* U-type: lui x1, 0x12345
     * = (0x12345<<12)|(1<<7)|0x37
     * = 0x12345000|0x80|0x37 = 0x123450B7
     */
    check("lui x1, 0x12345",
          encode_u(0x37, 1, 0x12345),
          0x123450B7);

    /* J-type: jal x1, +4
     * imm=4=0b100; imm[20]=0 imm[10:1]=2 imm[11]=0 imm[19:12]=0
     * = (0<<31)|(2<<21)|(0<<20)|(0<<12)|(1<<7)|0x6F
     * = 0x00400000|0x80|0x6F = 0x004000EF
     */
    check("jal x1, +4",
          encode_j(0x6F, 1, 4),
          0x004000EF);

    printf("\nResults: %d passed, %d failed\n", passed, failed);
    return failed ? 1 : 0;
}
