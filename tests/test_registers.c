#include <stdio.h>
#include <stdlib.h>

/* Include the module under test */
#include "../src/registers.h"

static int passed = 0;
static int failed = 0;

static void check(const char *expr, int got, int expected) {
    if (got == expected) {
        printf("  PASS  parse_register(\"%s\") = %d\n", expr, got);
        passed++;
    } else {
        printf("  FAIL  parse_register(\"%s\"): got %d, expected %d\n",
               expr, got, expected);
        failed++;
    }
}

int main(void) {
    printf("=== test_registers ===\n");

    /* x-notation */
    check("x0",  parse_register("x0"),  0);
    check("x1",  parse_register("x1"),  1);
    check("x5",  parse_register("x5"),  5);
    check("x10", parse_register("x10"), 10);
    check("x31", parse_register("x31"), 31);

    /* ABI names */
    check("zero", parse_register("zero"), 0);
    check("ra",   parse_register("ra"),   1);
    check("sp",   parse_register("sp"),   2);
    check("gp",   parse_register("gp"),   3);
    check("tp",   parse_register("tp"),   4);
    check("t0",   parse_register("t0"),   5);
    check("t1",   parse_register("t1"),   6);
    check("t2",   parse_register("t2"),   7);
    check("s0",   parse_register("s0"),   8);
    check("fp",   parse_register("fp"),   8);
    check("s1",   parse_register("s1"),   9);
    check("a0",   parse_register("a0"),  10);
    check("a1",   parse_register("a1"),  11);
    check("a7",   parse_register("a7"),  17);
    check("s2",   parse_register("s2"),  18);
    check("s11",  parse_register("s11"), 27);
    check("t3",   parse_register("t3"),  28);
    check("t6",   parse_register("t6"),  31);

    /* Invalid inputs */
    check("x32",    parse_register("x32"),   -1);
    check("x-1",    parse_register("x-1"),   -1);
    check("r1",     parse_register("r1"),    -1);
    check("",       parse_register(""),      -1);
    check("NULL",   parse_register(NULL),    -1);
    check("abc",    parse_register("abc"),   -1);

    printf("\nResults: %d passed, %d failed\n", passed, failed);
    return failed ? 1 : 0;
}
