# RISC-V RV32I Assembler

A two-pass assembler for a subset of the RISC-V RV32I instruction set,
written in modular C as part of CS219223 Computer System Laboratory Lab 8-4.

## Supported Instructions

| Category          | Instructions                                      |
|-------------------|---------------------------------------------------|
| R-type arithmetic | add sub and or xor sll srl sra slt sltu           |
| I-type arithmetic | addi andi ori xori slli srli srai slti sltiu      |
| Loads             | lb lbu lh lhu lw                                  |
| Stores            | sb sh sw                                          |
| Branches          | beq bne blt bge bltu bgeu                         |
| Jump              | jal jalr                                          |
| Upper immediate   | lui auipc                                         |

## Building

```sh
# Build the assembler
make assembler

# Build and run all unit tests
make test

# Clean all binaries
make clean
```

## Usage

```sh
./assembler <input.s> [output.hex]
```

If `output.hex` is omitted, the output is written to `<input>.hex`.

### Example

```sh
./assembler examples/test_case_1.s
```

Output is one 32-bit hex word per line, e.g.:

```
0x003100B3
0x00500093
```

## Repository Structure

```
riscv-assembler-lab/
├── Makefile
├── README.md
├── src/
│   ├── main.c          # Entry point
│   ├── assembler.c/h   # Two-pass pipeline controller
│   ├── parser.c/h      # Line parser (label + mnemonic + operands)
│   ├── registers.c/h   # Register name → number
│   ├── instr_table.c/h # Instruction specification table
│   ├── symbols.c/h     # Label symbol table
│   └── encode.c/h      # Bit-packing encoders (R/I/S/B/U/J)
├── tests/
│   ├── test_registers.c
│   ├── test_parser.c
│   ├── test_instr_table.c
│   ├── test_symbols.c
│   ├── test_encode.c
│   └── test_assembler.c
└── examples/
    ├── test_case_1.s      # ≥20 lines
    ├── test_case_2.s      # ≥50 lines
    ├── test_case_3.s      # ≥120 lines
    └── test_report.md     # Venus vs assembler comparison
```

## Module Summary

| Module      | Responsibility                    |
|-------------|-----------------------------------|
| main        | Program entry / CLI               |
| assembler   | Two-pass pipeline control         |
| parser      | Break text into label/mnemonic/ops|
| registers   | Convert register names to numbers |
| instr_table | Instruction metadata lookup       |
| symbols     | Label → address resolution        |
| encode      | Pack fields into 32-bit words     |
