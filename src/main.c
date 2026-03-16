#include "assembler.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

static void usage(const char *prog) {
    fprintf(stderr,
        "Usage: %s <input.s> [output.hex]\n"
        "\n"
        "  Assembles a RISC-V RV32I assembly file to hex machine code.\n"
        "  If no output file is given, uses '<input>.hex'.\n",
        prog);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        usage(argv[0]);
        return 1;
    }

    const char *input = argv[1];
    char output_buf[512];
    const char *output;

    if (argc >= 3) {
        output = argv[2];
    } else {
        /* Replace or append .hex extension */
        strncpy(output_buf, input, sizeof(output_buf) - 5);
        output_buf[sizeof(output_buf) - 5] = '\0';
        char *dot = strrchr(output_buf, '.');
        if (dot) *dot = '\0';
        strcat(output_buf, ".hex");
        output = output_buf;
    }

    printf("Assembling '%s' → '%s'\n", input, output);
    int rc = assemble_file(input, output);
    if (rc == 0)
        printf("Done.\n");
    else
        fprintf(stderr, "Assembly failed with errors.\n");

    return rc;
}
