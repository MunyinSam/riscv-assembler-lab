# Test Case 1 — ≥20 lines, exercising arithmetic, memory, and control
# Computes sum of integers 1..10 and stores result in memory

        addi    x1, x0, 0       # x1 = sum = 0
        addi    x2, x0, 1       # x2 = i = 1
        addi    x3, x0, 10      # x3 = limit = 10
        addi    x5, x0, 100     # x5 = base address for store

loop:   add     x1, x1, x2      # sum += i
        addi    x2, x2, 1       # i++
        blt     x2, x3, cont    # if i < limit goto cont
        beq     x2, x3, cont    # if i == limit goto cont (include 10)
        jal     x0, done        # else done

cont:   bge     x2, x3, store   # if i >= limit, store and stop
        jal     x0, loop        # else loop again

store:  add     x1, x1, x2      # add final i (handles off-by-one)
        sw      x1, 0(x5)       # mem[100] = sum

        # Demonstrate more instructions
        lw      x6, 0(x5)       # x6 = mem[100]  (load back)
        sub     x7, x6, x3      # x7 = sum - 10
        and     x8, x6, x7      # x8 = sum & (sum-10)
        or      x9, x6, x3      # x9 = sum | 10
        xor     x10, x6, x3     # x10 = sum ^ 10
        sll     x11, x3, x2     # x11 = 10 << i
        srl     x11, x11, x2    # x11 >>= i  (restore)
        slt     x12, x7, x0     # x12 = (x7 < 0) ? 1 : 0

done:   addi    x0, x0, 0       # NOP / halt
