#include "parser.h"
#include <string.h>
#include <ctype.h>
#include <stdio.h>

/* Trim leading and trailing whitespace in-place */
static char *trim(char *s) {
    while (isspace((unsigned char)*s)) s++;
    char *end = s + strlen(s) - 1;
    while (end > s && isspace((unsigned char)*end)) *end-- = '\0';
    return s;
}

int parse_line(const char *line, ParsedLine *out) {
    if (!line || !out) return 0;

    /* Work on a mutable copy */
    char buf[512];
    strncpy(buf, line, sizeof(buf) - 1);
    buf[sizeof(buf) - 1] = '\0';

    /* Strip inline comments (# or ; starts a comment) */
    char *comment = strchr(buf, '#');
    if (!comment) comment = strchr(buf, ';');
    if (comment) *comment = '\0';

    char *p = trim(buf);
    if (strlen(p) == 0) return 0; /* blank or comment-only line */

    /* Initialise output */
    memset(out, 0, sizeof(*out));

    /* Check for a label (ends with ':') */
    char *colon = strchr(p, ':');
    if (colon) {
        /* Label is everything before the colon */
        *colon = '\0';
        char *lbl = trim(p);
        strncpy(out->label, lbl, MAX_TOKEN_LEN - 1);
        p = trim(colon + 1);
    }

    if (strlen(p) == 0) return 1; /* Line only had a label */

    /* First token is the mnemonic */
    char *tok = strtok(p, " \t,()");
    if (!tok) return 1;
    strncpy(out->mnemonic, tok, MAX_TOKEN_LEN - 1);

    /* Remaining tokens are operands */
    out->num_operands = 0;
    while ((tok = strtok(NULL, " \t,()")) != NULL &&
           out->num_operands < MAX_OPERANDS) {
        char *t = trim(tok);
        if (strlen(t) == 0) continue;
        strncpy(out->operands[out->num_operands], t, MAX_TOKEN_LEN - 1);
        out->num_operands++;
    }

    return 1;
}
