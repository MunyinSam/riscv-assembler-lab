#ifndef ASSEMBLER_H
#define ASSEMBLER_H

/*
 * assemble_file: read an assembly source file and write 32-bit hex
 * machine code words (one per line) to an output file.
 *
 * input_path  – path to the .s source file
 * output_path – path to the output file (created/overwritten)
 *
 * Returns 0 on success, non-zero on error.
 */
int assemble_file(const char *input_path, const char *output_path);

#endif /* ASSEMBLER_H */
