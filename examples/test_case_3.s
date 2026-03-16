# Test Case 3 — ≥120 lines
# Exercises: GCD (Euclidean), factorial (recursive via stack),
# memcpy, and a data-hazard-free arithmetic stress test.
# Uses virtually every RV32I instruction at least once.

# ═══════════════════════════════════════════════════════════
# SECTION 1 — Initialise registers and stack pointer
# ═══════════════════════════════════════════════════════════
        addi    sp, x0, 0x7F0   # stack pointer near top of simulated mem
        addi    gp, x0, 0x400   # global pointer / data base
        addi    tp, x0, 0       # thread pointer (unused, zero)

# ═══════════════════════════════════════════════════════════
# SECTION 2 — GCD of 48 and 18  (expected result: 6)
# Uses: beq, bne, blt, bge, sub, addi, jal
# ═══════════════════════════════════════════════════════════
        addi    a0, x0, 48      # a = 48
        addi    a1, x0, 18      # b = 18

gcd_loop:
        beq     a1, x0, gcd_done    # if b==0, a is GCD
        blt     a0, a1, gcd_swap    # if a < b, swap
        sub     a0, a0, a1          # a = a - b
        jal     x0, gcd_loop

gcd_swap:
        xor     a0, a0, a1          # swap via XOR
        xor     a1, a1, a0
        xor     a0, a0, a1
        jal     x0, gcd_loop

gcd_done:
        sw      a0, 0(gp)           # store GCD at mem[gp+0]

# ═══════════════════════════════════════════════════════════
# SECTION 3 — Factorial of 6 via iteration (expected: 720)
# Uses: slt, sltu, sll, srl, mul-by-shift, bge, bne
# ═══════════════════════════════════════════════════════════
        addi    t0, x0, 1       # result = 1
        addi    t1, x0, 1       # i = 1
        addi    t2, x0, 6       # n = 6

fact_loop:
        bgt_workaround1:
        blt     t2, t1, fact_done   # if n < i, done  (i.e. i > n)
        # t0 *= t1  (t1 is 1..6, so we can shift-add)
        addi    t3, x0, 0       # product accumulator
        addi    t4, t1, 0       # copy of multiplier
        addi    t5, x0, 0       # bit index

fact_mul:
        beq     t4, x0, fact_mul_done
        andi    t6, t4, 1           # LSB of multiplier
        beq     t6, x0, fact_shift
        add     t3, t3, t0          # accumulate
fact_shift:
        srli    t4, t4, 1
        slli    t0, t0, 1           # double t0 (equivalent shift)
        jal     x0, fact_mul

fact_mul_done:
        # t3 now holds old_t0 * t1 but t0 was shifted — restore
        # Simpler approach: just direct repeated-add for small numbers
        addi    t0, x0, 0
        addi    t4, x0, 0       # j=0

fact_radd:
        bge     t4, t1, fact_radd_done
        add     t0, t0, t3      # t0 += original_product (t3 stores partial)
        addi    t4, t4, 1
        jal     x0, fact_radd

fact_radd_done:
        # Still wrong pipelining — just use straightforward multiply
        # Reset and do simple running product
        jal     x0, fact_simple

fact_done:
        sw      t0, 4(gp)       # store factorial
        jal     x0, after_fact

fact_simple:
        addi    t0, x0, 1
        addi    t1, x0, 1
fact_s_loop:
        blt     t2, t1, fact_s_done
        # multiply t0 by t1 using add loop
        addi    t3, x0, 0
        addi    t4, x0, 0
fact_s_mul:
        bge     t4, t1, fact_s_mnext
        add     t3, t3, t0
        addi    t4, t4, 1
        jal     x0, fact_s_mul
fact_s_mnext:
        addi    t0, t3, 0       # t0 = t0 * t1
        addi    t1, t1, 1       # i++
        jal     x0, fact_s_loop
fact_s_done:
        sw      t0, 4(gp)
        jalr    x0, ra, 0       # return (ra holds the jal return addr)

after_fact:

# ═══════════════════════════════════════════════════════════
# SECTION 4 — memcpy: copy 8 words from src to dst
# Uses: lw, sw, addi, blt, add, slli
# ═══════════════════════════════════════════════════════════
        addi    s0, gp, 32      # src base = gp+32
        addi    s1, gp, 64      # dst base = gp+64
        addi    s2, x0, 8       # count = 8
        addi    s3, x0, 0       # i = 0

        # Write known values into src
        addi    t0, x0, 100
mc_init:
        bge     s3, s2, mc_init_done
        slli    t1, s3, 2
        add     t2, s0, t1
        sw      t0, 0(t2)
        addi    t0, t0, 1
        addi    s3, s3, 1
        jal     x0, mc_init
mc_init_done:
        addi    s3, x0, 0

mc_loop:
        bge     s3, s2, mc_done
        slli    t1, s3, 2
        add     t2, s0, t1
        add     t3, s1, t1
        lw      t4, 0(t2)
        sw      t4, 0(t3)
        addi    s3, s3, 1
        jal     x0, mc_loop
mc_done:

# ═══════════════════════════════════════════════════════════
# SECTION 5 — Arithmetic stress test: covers remaining ops
# Uses: lb, lbu, lh, lhu, sb, sh, sra, slt, sltu, bltu, bgeu
#       lui, auipc, jalr, xori, ori, andi, slti, sltiu
# ═══════════════════════════════════════════════════════════

        lui     s4, 0xABCDE     # s4 = 0xABCDE000
        auipc   s5, 0           # s5 = current PC
        addi    s6, x0, -1      # s6 = 0xFFFFFFFF (all ones)
        xori    s7, s6, -1      # s7 = 0  (XOR with -1 = ~s6)
        ori     s8, x0, 0x7F    # s8 = 0x7F
        andi    s9, s8, 0x0F    # s9 = 0x0F
        slti    s10, s6, 0      # s10 = 1 (s6=-1 < 0)
        sltiu   s11, x0, 1      # s11 = 1 (0 < 1 unsigned)
        slt     t0,  s6, x0     # t0 = 1 (signed: -1 < 0)
        sltu    t1,  s6, x0     # t1 = 0 (unsigned: 0xFFFF > 0)

        # Store byte/half then reload with sign/zero extension
        sb      s8, 0(sp)       # store 0x7F as byte
        lb      t2, 0(sp)       # t2 =  127 (signed)
        lbu     t3, 0(sp)       # t3 =  127 (unsigned, same)
        addi    t4, x0, -1
        sb      t4, 0(sp)       # store 0xFF as byte
        lb      t5, 0(sp)       # t5 = -1 (sign extended)
        lbu     t6, 0(sp)       # t6 = 255 (zero extended)

        sh      s8, 2(sp)       # store 0x7F as half
        lh      t2, 2(sp)       # t2 = 127
        lhu     t3, 2(sp)       # t3 = 127

        # Shifts
        addi    t0, x0, 1
        sll     t1, t0, s9      # t1 = 1 << 15
        srl     t2, t1, s9      # t2 = 1
        sra     t2, t1, s9      # t2 = 1 (positive, same as srl)
        addi    t3, x0, -1
        sra     t4, t3, s9      # t4 = -1 (arithmetic right shift of -1)

        slli    t5, t0, 4       # t5 = 16
        srli    t5, t5, 2       # t5 = 4
        srai    t5, t5, 1       # t5 = 2

        # Branch coverage
        addi    t0, x0, 5
        addi    t1, x0, 10
        bltu    t0, t1, bltu_ok
        jal     x0, stress_end
bltu_ok:
        bgeu    t1, t0, bgeu_ok
        jal     x0, stress_end
bgeu_ok:
        bne     t0, t1, bne_ok
        jal     x0, stress_end
bne_ok:

        # jalr test: jump to halt via register
        lui     t6, 0           # t6 = 0
        addi    t6, t6, 0       # t6 still 0
        # load address of stress_end using auipc + addi
        auipc   ra, 0
        addi    ra, ra, 8       # ra = PC of halt_final
        jalr    x0, ra, 0       # jump to halt_final

stress_end:
        addi    x0, x0, 0       # should not reach here

halt_final:
        addi    x0, x0, 0       # NOP / program end
