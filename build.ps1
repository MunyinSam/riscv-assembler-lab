Set-Location "d:\Code\Uni\lab8_4"

$CFLAGS = @("-Wall", "-Wextra", "-Isrc", "-std=c99")

function Build($out, $srcs) {
    Write-Host "Building $out ..."
    $args = $CFLAGS + $srcs + @("-o", $out)
    & gcc @args
    if ($LASTEXITCODE -ne 0) {
        Write-Host "FAILED: $out" -ForegroundColor Red
        exit 1
    }
    Write-Host "OK: $out" -ForegroundColor Green
}

# Main assembler
Build "assembler.exe" @(
    "src\main.c","src\assembler.c","src\parser.c",
    "src\registers.c","src\instr_table.c","src\symbols.c","src\encode.c"
)

# Unit tests
Build "test_registers.exe"  @("tests\test_registers.c", "src\registers.c")
Build "test_parser.exe"     @("tests\test_parser.c",    "src\parser.c")
Build "test_instr_table.exe"@("tests\test_instr_table.c","src\instr_table.c")
Build "test_symbols.exe"    @("tests\test_symbols.c",   "src\symbols.c")
Build "test_encode.exe"     @("tests\test_encode.c",    "src\encode.c")
Build "test_assembler.exe"  @(
    "tests\test_assembler.c","src\assembler.c","src\parser.c",
    "src\registers.c","src\instr_table.c","src\symbols.c","src\encode.c"
)

Write-Host ""
Write-Host "=== Running unit tests ===" -ForegroundColor Cyan

$tests = @("test_registers.exe","test_parser.exe","test_instr_table.exe",
           "test_symbols.exe","test_encode.exe","test_assembler.exe")
$allOk = $true
foreach ($t in $tests) {
    Write-Host "`n--- $t ---"
    & ".\$t"
    if ($LASTEXITCODE -ne 0) { $allOk = $false }
}

Write-Host ""
Write-Host "=== Assembling example files ===" -ForegroundColor Cyan
& .\assembler.exe examples\test_case_1.s examples\test_case_1.hex
& .\assembler.exe examples\test_case_2.s examples\test_case_2.hex
& .\assembler.exe examples\test_case_3.s examples\test_case_3.hex

Write-Host ""
if ($allOk) {
    Write-Host "ALL TESTS PASSED" -ForegroundColor Green
} else {
    Write-Host "SOME TESTS FAILED" -ForegroundColor Red
    exit 1
}
