# ────────────────────────────────────────────────────────────────────────────
# RISC-V RV32I Assembler — Makefile
# ────────────────────────────────────────────────────────────────────────────

CC      = gcc
CFLAGS  = -Wall -Wextra -Isrc -std=c99

SRC = src/main.c        \
      src/assembler.c   \
      src/parser.c      \
      src/registers.c   \
      src/instr_table.c \
      src/symbols.c     \
      src/encode.c

LIB_SRC = src/assembler.c   \
           src/parser.c      \
           src/registers.c   \
           src/instr_table.c \
           src/symbols.c     \
           src/encode.c

# ── Main assembler binary ────────────────────────────────────────────────────
assembler: $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o assembler

# ── Individual unit test binaries ────────────────────────────────────────────
test_registers: tests/test_registers.c src/registers.c
	$(CC) $(CFLAGS) tests/test_registers.c src/registers.c -o test_registers

test_parser: tests/test_parser.c src/parser.c
	$(CC) $(CFLAGS) tests/test_parser.c src/parser.c -o test_parser

test_instr_table: tests/test_instr_table.c src/instr_table.c
	$(CC) $(CFLAGS) tests/test_instr_table.c src/instr_table.c -o test_instr_table

test_symbols: tests/test_symbols.c src/symbols.c
	$(CC) $(CFLAGS) tests/test_symbols.c src/symbols.c -o test_symbols

test_encode: tests/test_encode.c src/encode.c
	$(CC) $(CFLAGS) tests/test_encode.c src/encode.c -o test_encode

test_assembler: tests/test_assembler.c $(LIB_SRC)
	$(CC) $(CFLAGS) tests/test_assembler.c $(LIB_SRC) -o test_assembler

# ── Run all tests ─────────────────────────────────────────────────────────────
test: test_registers test_parser test_instr_table test_symbols test_encode test_assembler
	@echo "=== Running all unit tests ==="
	@./test_registers  && echo OK || echo FAILED
	@./test_parser     && echo OK || echo FAILED
	@./test_instr_table && echo OK || echo FAILED
	@./test_symbols    && echo OK || echo FAILED
	@./test_encode     && echo OK || echo FAILED
	@./test_assembler  && echo OK || echo FAILED
	@echo "=== Done ==="

# ── Clean ─────────────────────────────────────────────────────────────────────
clean:
	del /f /q assembler.exe test_registers.exe test_parser.exe \
	          test_instr_table.exe test_symbols.exe \
	          test_encode.exe test_assembler.exe \
	          assembler test_registers test_parser \
	          test_instr_table test_symbols test_encode test_assembler \
	          examples\*.hex 2>nul || true

.PHONY: assembler test clean
