#ifndef SYMBOLS_H
#define SYMBOLS_H

#define MAX_SYMBOLS 256
#define MAX_LABEL_LEN 64

/*
 * Symbol table: maps label strings to 32-bit addresses.
 */
typedef struct {
    char         name[MAX_LABEL_LEN];
    unsigned int address;
} Symbol;

typedef struct {
    Symbol entries[MAX_SYMBOLS];
    int    count;
} SymbolTable;

/* Initialise a symbol table. */
void symbols_init(SymbolTable *table);

/*
 * symbols_add: insert a label with the given address.
 * Returns  0 on success.
 * Returns -1 if the table is full.
 * Returns -2 if the label already exists (duplicate label).
 */
int symbols_add(SymbolTable *table, const char *name, unsigned int address);

/*
 * symbols_find: look up a label.
 * Returns the address on success, or -1 if not found.
 */
int symbols_find(const SymbolTable *table, const char *name);

#endif /* SYMBOLS_H */
