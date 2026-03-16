@echo off
gcc -Wall -Wextra -Isrc -std=c99 src/main.c src/assembler.c src/parser.c src/registers.c src/instr_table.c src/symbols.c src/encode.c -o assembler.exe
if %errorlevel% neq 0 goto fail
echo [BUILD] assembler.exe OK

gcc -Wall -Wextra -Isrc -std=c99 tests/test_registers.c src/registers.c -o test_registers.exe
if %errorlevel% neq 0 goto fail
echo [BUILD] test_registers.exe OK

gcc -Wall -Wextra -Isrc -std=c99 tests/test_parser.c src/parser.c -o test_parser.exe
if %errorlevel% neq 0 goto fail
echo [BUILD] test_parser.exe OK

gcc -Wall -Wextra -Isrc -std=c99 tests/test_instr_table.c src/instr_table.c -o test_instr_table.exe
if %errorlevel% neq 0 goto fail
echo [BUILD] test_instr_table.exe OK

gcc -Wall -Wextra -Isrc -std=c99 tests/test_symbols.c src/symbols.c -o test_symbols.exe
if %errorlevel% neq 0 goto fail
echo [BUILD] test_symbols.exe OK

gcc -Wall -Wextra -Isrc -std=c99 tests/test_encode.c src/encode.c -o test_encode.exe
if %errorlevel% neq 0 goto fail
echo [BUILD] test_encode.exe OK

gcc -Wall -Wextra -Isrc -std=c99 tests/test_assembler.c src/assembler.c src/parser.c src/registers.c src/instr_table.c src/symbols.c src/encode.c -o test_assembler.exe
if %errorlevel% neq 0 goto fail
echo [BUILD] test_assembler.exe OK

echo.
echo === Running tests ===
test_registers.exe
test_parser.exe
test_instr_table.exe
test_symbols.exe
test_encode.exe
test_assembler.exe

echo.
echo === Assembling examples ===
assembler.exe examples/test_case_1.s examples/test_case_1.hex
assembler.exe examples/test_case_2.s examples/test_case_2.hex
assembler.exe examples/test_case_3.s examples/test_case_3.hex

echo.
echo === All done ===
exit /b 0

:fail
echo BUILD FAILED
exit /b 1
