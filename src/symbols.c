#include "symbols.h"
#include <string.h>
#include <stdio.h>

void symbols_init(SymbolTable *table) {
    table->count = 0;
}

int symbols_add(SymbolTable *table, const char *name, unsigned int address) {
    if (table->count >= MAX_SYMBOLS) return -1;

    /* Check for duplicates */
    for (int i = 0; i < table->count; i++) {
        if (strcmp(table->entries[i].name, name) == 0) {
            fprintf(stderr, "Error: duplicate label '%s'\n", name);
            return -2;
        }
    }

    strncpy(table->entries[table->count].name, name, MAX_LABEL_LEN - 1);
    table->entries[table->count].name[MAX_LABEL_LEN - 1] = '\0';
    table->entries[table->count].address = address;
    table->count++;
    return 0;
}

int symbols_find(const SymbolTable *table, const char *name) {
    for (int i = 0; i < table->count; i++) {
        if (strcmp(table->entries[i].name, name) == 0)
            return (int)table->entries[i].address;
    }
    return -1;
}
