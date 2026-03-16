#ifndef PARSER_H
#define PARSER_H

#define MAX_OPERANDS 4
#define MAX_TOKEN_LEN 64

/*
 * ParsedLine: structured representation of one line of assembly.
 *   label    – optional label (empty string if absent)
 *   mnemonic – instruction mnemonic (e.g. "add", "beq")
 *   operands – array of operand strings
 *   num_operands – number of operands found
 */
typedef struct {
    char label[MAX_TOKEN_LEN];
    char mnemonic[MAX_TOKEN_LEN];
    char operands[MAX_OPERANDS][MAX_TOKEN_LEN];
    int  num_operands;
} ParsedLine;

/*
 * parse_line: parse one line of RISC-V assembly text into a ParsedLine.
 * Returns 1 on success, 0 if the line is empty/comment/blank.
 * The input string is not modified.
 */
int parse_line(const char *line, ParsedLine *out);

#endif /* PARSER_H */
