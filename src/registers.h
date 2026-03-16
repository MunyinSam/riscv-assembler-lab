#ifndef REGISTERS_H
#define REGISTERS_H

/*
 * parse_register: convert a register name string to its integer number.
 * Accepts "x0"–"x31" and ABI names (zero, ra, sp, gp, tp, t0–t6,
 * s0–s11, a0–a7, fp).
 * Returns the register number (0–31) or -1 for invalid input.
 */
int parse_register(const char *name);

#endif /* REGISTERS_H */
