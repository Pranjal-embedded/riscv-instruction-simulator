#!/bin/bash
# Builds every test with a RISC-V cross compiler and runs it on the simulator.
# Override the compiler prefix if needed:  CROSS=riscv32-unknown-elf- ./tests/run_tests.sh
cd "$(dirname "$0")/.."
CROSS=${CROSS:-riscv64-unknown-elf-}
SIM=./rv32i-sim
FLAGS="-march=rv32im -mabi=ilp32 -nostdlib -ffreestanding -O1 -Wl,--no-warn-rwx-segments -T programs/link.ld"
mkdir -p tests/build
pass=0; fail=0

report() { if [ "$1" = ok ]; then echo "PASS  $2"; pass=$((pass+1)); else echo "FAIL  $2"; fail=$((fail+1)); fi; }

for f in tests/asm/test_*.S; do
    n=$(basename "$f" .S)
    ${CROSS}gcc $FLAGS -Itests/asm "$f" -o tests/build/$n.elf || { report no $n; continue; }
    $SIM tests/build/$n.elf --quiet --max 100000; [ $? -eq 0 ] && report ok $n || report no $n
done

run_c() {   # name, expected output
    ${CROSS}gcc $FLAGS -Itests/c programs/start.S tests/c/$1.c -o tests/build/$1.elf -lgcc || { report no $1; return; }
    out=$($SIM tests/build/$1.elf --quiet --max 1000000)
    [ "$out" = "$2" ] && report ok $1 || { echo "  expected: $2"; echo "  got:      $out"; report no $1; }
}
run_c factorial      "Factorial of 5 = 120"
run_c fibonacci      "Fibonacci: 0 1 1 2 3 5 8 13 21 34"
run_c bubble_sort    "Sorted: 1 2 3 5 7 9"
run_c string_reverse "Reversed: olleh"

echo "Passed: $pass  Failed: $fail"
[ $fail -eq 0 ]
