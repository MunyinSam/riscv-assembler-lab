#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../src/assembler.h"

static int passed = 0, failed = 0;

/* Write a small assembly snippet to a temp file, assemble it,
 * then compare the first output line to the expected hex. */
static void check_asm(const char *desc, const char *asm_src,
                       const char *expected_first_word) {
    /* Write source */
    FILE *f = fopen("_test_tmp.s", "w");
    if (!f) { printf("  FAIL  %s: cannot create temp file\n", desc); failed++; return; }
    fputs(asm_src, f);
    fclose(f);

    /* Assemble */
    int rc = assemble_file("_test_tmp.s", "_test_tmp.hex");
    if (rc != 0) {
        printf("  FAIL  %s: assembler returned error\n", desc);
        failed++;
        return;
    }

    /* Read first output line */
    f = fopen("_test_tmp.hex", "r");
    if (!f) { printf("  FAIL  %s: cannot open output\n", desc); failed++; return; }
    char line[64];
    fgets(line, sizeof(line), f);
    fclose(f);

    /* Strip newline */
    line[strcspn(line, "\r\n")] = '\0';

    if (strcmp(line, expected_first_word) == 0) {
        printf("  PASS  %-35s  %s\n", desc, line);
        passed++;
    } else {
        printf("  FAIL  %-35s  got %s, expected %s\n",
               desc, line, expected_first_word);
        failed++;
    }
}

int main(void) {
    printf("=== test_assembler ===\n");

    /* add x1, x2, x3 */
    check_asm("add x1,x2,x3", "add x1, x2, x3\n", "0x003100B3");

    /* addi x1, x0, 5 */
    check_asm("addi x1,x0,5", "addi x1, x0, 5\n", "0x00500093");

    /* lw x1, 8(x2) */
    check_asm("lw x1,8(x2)", "lw x1, 8(x2)\n", "0x00812083");

    /* sw x3, 4(x5) */
    check_asm("sw x3,4(x5)", "sw x3, 4(x5)\n", "0x0032A223");

    /* beq with label resolution:
     *   beq x1, x2, done   (at PC=0)
     *   addi x1, x0, 1     (at PC=4)
     *   done: add x0, x0, x0
     * offset = 8 − 0 = 8 */
    check_asm("beq x1,x2,done (+8)",
              "beq x1, x2, done\n"
              "addi x1, x0, 1\n"
              "done: add x0, x0, x0\n",
              "0x00208463");

    /* jal x1, target  offset=8 */
    check_asm("jal x1,target (+8)",
              "jal x1, target\n"
              "addi x0, x0, 0\n"
              "target: add x0, x0, x0\n",
              "0x008000EF");

    /* sub x3, x3, x1 */
    check_asm("sub x3,x3,x1", "sub x3, x3, x1\n", "0x401181B3");

    printf("\nResults: %d passed, %d failed\n", passed, failed);

    /* Cleanup */
    remove("_test_tmp.s");
    remove("_test_tmp.hex");

    return failed ? 1 : 0;
}
