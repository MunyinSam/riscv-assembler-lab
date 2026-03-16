#include <stdio.h>
#include <string.h>
#include "../src/parser.h"

static int passed = 0, failed = 0;

static void ok(const char *desc) {
    printf("  PASS  %s\n", desc); passed++;
}
static void fail(const char *desc, const char *detail) {
    printf("  FAIL  %s: %s\n", desc, detail); failed++;
}

int main(void) {
    printf("=== test_parser ===\n");
    ParsedLine pl;

    /* Basic R-type */
    parse_line("add x1, x2, x3", &pl);
    if (strcmp(pl.mnemonic, "add") == 0 && pl.num_operands == 3 &&
        strcmp(pl.operands[0], "x1") == 0)
        ok("R-type parse: add x1, x2, x3");
    else fail("R-type parse", pl.mnemonic);

    /* Label + instruction */
    parse_line("loop: addi x1, x0, 5", &pl);
    if (strcmp(pl.label, "loop") == 0 &&
        strcmp(pl.mnemonic, "addi") == 0 &&
        pl.num_operands == 3)
        ok("Label + instruction: loop: addi x1, x0, 5");
    else fail("Label + instruction", pl.label);

    /* Label-only line */
    int ret = parse_line("start:", &pl);
    if (ret == 1 && strcmp(pl.label, "start") == 0 && pl.mnemonic[0] == '\0')
        ok("Label-only line: start:");
    else fail("Label-only line", "mnemonic not empty or bad label");

    /* Comment line → returns 0 */
    ret = parse_line("# this is a comment", &pl);
    if (ret == 0)
        ok("Comment line returns 0");
    else fail("Comment line", "should return 0");

    /* Blank line → returns 0 */
    ret = parse_line("   ", &pl);
    if (ret == 0)
        ok("Blank line returns 0");
    else fail("Blank line", "should return 0");

    /* Load with offset syntax: lw x1, 8(x2) */
    parse_line("lw x1, 8(x2)", &pl);
    if (strcmp(pl.mnemonic, "lw") == 0 && pl.num_operands == 3 &&
        strcmp(pl.operands[0], "x1") == 0 &&
        strcmp(pl.operands[1], "8") == 0 &&
        strcmp(pl.operands[2], "x2") == 0)
        ok("Load offset syntax: lw x1, 8(x2)");
    else fail("Load offset syntax", "wrong operand split");

    /* Store: sw x3, 4(x5) */
    parse_line("sw x3, 4(x5)", &pl);
    if (strcmp(pl.mnemonic, "sw") == 0 && pl.num_operands == 3 &&
        strcmp(pl.operands[2], "x5") == 0)
        ok("Store syntax: sw x3, 4(x5)");
    else fail("Store syntax", "wrong parse");

    /* Branch: beq x1, x2, loop */
    parse_line("beq x1, x2, loop", &pl);
    if (strcmp(pl.mnemonic, "beq") == 0 && pl.num_operands == 3 &&
        strcmp(pl.operands[2], "loop") == 0)
        ok("Branch: beq x1, x2, loop");
    else fail("Branch", "wrong operand 2");

    /* Inline comment stripped */
    parse_line("add x1, x2, x3  # compute sum", &pl);
    if (strcmp(pl.mnemonic, "add") == 0 && pl.num_operands == 3)
        ok("Inline comment stripped");
    else fail("Inline comment", "not stripped");

    printf("\nResults: %d passed, %d failed\n", passed, failed);
    return failed ? 1 : 0;
}
