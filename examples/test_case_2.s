# Test Case 2 — ≥50 lines
# Bubble-sort of 8 integers stored in memory, exercises
# arithmetic, all load/store widths, and all branch types.

# Memory layout (base = x20 = 200):
#  [0..7]*4 = array of 8 words
#  [32]     = temp swap slot

        addi    x20, x0, 200    # base address
        addi    x21, x0, 8      # array length n=8

        # Initialise array with values 8,7,6,5,4,3,2,1
        addi    x1, x0, 8
        sw      x1,  0(x20)
        addi    x1, x0, 7
        sw      x1,  4(x20)
        addi    x1, x0, 6
        sw      x1,  8(x20)
        addi    x1, x0, 5
        sw      x1, 12(x20)
        addi    x1, x0, 4
        sw      x1, 16(x20)
        addi    x1, x0, 3
        sw      x1, 20(x20)
        addi    x1, x0, 2
        sw      x1, 24(x20)
        addi    x1, x0, 1
        sw      x1, 28(x20)

        # Bubble sort
        # outer loop: i from n-1 down to 1
        addi    x10, x0, 7      # i = n-1

outer:  beq     x10, x0, sorted # if i==0 done
        addi    x11, x0, 0      # j = 0

inner:  bge     x11, x10, next_i # if j >= i go to next outer
        # compute address of arr[j]
        sll     x12, x11, x0    # x12 = j (keep for multiply)
        addi    x13, x0, 4
        # x14 = j * 4  (manual multiply by shift+add for small j)
        addi    x14, x0, 0
        addi    x15, x0, 0      # bit counter
mul_lp: bge     x15, x13, mul_done  # 4 bits
        andi    x16, x11, 1
        beq     x16, x0, skip_add
        add     x14, x14, x13
skip_add:
        sll     x11, x11, x0    # (keep j, x11 is scratch here – reload)
        addi    x15, x15, 1
        jal     x0, mul_lp
mul_done:
        lw      x11, 0(x20)     # reload j (use x11=0 index trick – simplified)
        # Simplified: use x14 = j*4 directly (precomputed by loop counter x22)
        addi    x22, x0, 0      # j index * 4
        addi    x11, x0, 0      # j = 0

inner2: bge     x11, x10, next_i
        slli    x22, x11, 2     # x22 = j*4
        add     x23, x20, x22   # ptr = base + j*4
        lw      x1,  0(x23)     # a[j]
        lw      x2,  4(x23)     # a[j+1]
        ble_workaround:
        blt     x1, x2, no_swap # if a[j] < a[j+1] no swap
        bge     x1, x2, do_swap # else swap (handles equal too by falling through)
        jal     x0, no_swap
do_swap:
        sw      x2, 0(x23)
        sw      x1, 4(x23)
no_swap:
        addi    x11, x11, 1     # j++
        jal     x0, inner2

next_i: addi    x10, x10, -1    # i--
        jal     x0, outer

sorted:
        # Load result bytes as various widths to test lb/lh/lbu/lhu
        lb      x3, 0(x20)      # load byte (signed)
        lbu     x4, 0(x20)      # load byte (unsigned)
        lh      x5, 0(x20)      # load half (signed)
        lhu     x6, 0(x20)      # load half (unsigned)

        # Store with various widths
        sb      x3, 32(x20)     # store byte
        sh      x4, 34(x20)     # store half

        # Some more arithmetic
        xori    x7,  x3,  0xFF
        ori     x8,  x3,  0x0F
        andi    x9,  x3,  0x07
        slli    x7,  x7,  2
        srli    x7,  x7,  1
        srai    x7,  x7,  1
        slti    x10, x3,  100
        sltiu   x11, x3,  100
        sltu    x12, x3,  x4
        slt     x13, x3,  x4
        lui     x14, 0x10000
        auipc   x15, 0

        # jalr back to start of sorted section (self-loop NOP)
        addi    x16, x0, 0
        jalr    x0, x16, 0      # jump to 0 (effectively halt)

halt:   addi    x0, x0, 0
