#include <stdio.h>
#include <string.h>
#include "../src/symbols.h"

static int passed = 0, failed = 0;

#define CHECK(cond, msg) \
    do { if (cond) { printf("  PASS  %s\n", msg); passed++; } \
         else      { printf("  FAIL  %s\n", msg); failed++; } } while(0)

int main(void) {
    printf("=== test_symbols ===\n");
    SymbolTable t;
    symbols_init(&t);

    /* Empty table lookup */
    CHECK(symbols_find(&t, "loop") == -1, "empty table → not found");

    /* Insert and find */
    CHECK(symbols_add(&t, "start", 0) == 0, "add 'start'=0");
    CHECK(symbols_add(&t, "loop",  12) == 0, "add 'loop'=12");
    CHECK(symbols_add(&t, "done",  24) == 0, "add 'done'=24");

    CHECK(symbols_find(&t, "start") == 0,  "find 'start'=0");
    CHECK(symbols_find(&t, "loop")  == 12, "find 'loop'=12");
    CHECK(symbols_find(&t, "done")  == 24, "find 'done'=24");

    /* Duplicate label */
    CHECK(symbols_add(&t, "loop", 100) == -2, "duplicate label returns -2");

    /* Count unchanged after duplicate attempt */
    CHECK(t.count == 3, "count stays 3 after failed duplicate");

    /* Not-found after inserts */
    CHECK(symbols_find(&t, "foo") == -1, "'foo' not found");

    printf("\nResults: %d passed, %d failed\n", passed, failed);
    return failed ? 1 : 0;
}
