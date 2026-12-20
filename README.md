# RV32IM Instruction Set Simulator (in C)

A software model of a RISC-V CPU. It loads a compiled program into simulated memory and runs the
fetch -> decode -> execute loop one instruction at a time.

**Supported:** all of RV32I (arithmetic, logic, shifts, loads/stores of 8/16/32 bits with correct sign
extension, branches, JAL/JALR, LUI/AUIPC, ECALL/EBREAK, FENCE as no-op) plus the M extension
(MUL/MULH/MULHSU/MULHU/DIV/DIVU/REM/REMU).

## Memory map
| Address      | What                                         |
|--------------|----------------------------------------------|
| `0x00000000` | 1 MB RAM (code, data, stack; little-endian)  |
| `0x10000000` | UART: a store here prints one character      |

`ecall` halts the simulator. The exit code is the value in `a0`.

## Build and run
```
make                                   # builds ./rv32i-sim
./rv32i-sim prog.elf                   # run (ELF or raw .bin loaded at address 0)
./rv32i-sim prog.elf --trace           # print every executed instruction
./rv32i-sim prog.elf --debug           # interactive debugger
./rv32i-sim prog.elf --max 100000      # stop after N instructions (catches infinite loops)
./rv32i-sim prog.elf --quiet           # no summary at the end
```

## Compile your own C program
```
riscv64-unknown-elf-gcc -march=rv32im -mabi=ilp32 -nostdlib -ffreestanding -O1 \
    -T programs/link.ld programs/start.S myprog.c -o myprog.elf -lgcc
./rv32i-sim myprog.elf
```
(Use `riscv32-unknown-elf-gcc` if that is the toolchain you installed.)
Print by writing characters to `*(volatile char *)0x10000000` (see `tests/c/common.h`).

## Debugger commands
`step`/`s`, `continue`/`c`, `break <addr>`/`b`, `delete <addr>`, `list`, `regs`/`r`,
`mem <addr> [n]`, `trace on|off`, `quit`/`q`.

## Trace format
```
PC=0x0000006c  0x00112e23  sw     mem[0x000ffffc] = 0x24
PC=0x00000070  0x04600713  addi   a4: 0x00000000 -> 0x00000046
PC=0x00000010  0x0062f863  bgeu   taken -> PC=0x00000020
```

## Tests
`make test` assembles/compiles every test in `tests/` with the cross compiler and runs it.
Assembly tests self-check (exit code 0 = pass); C tests compare the printed output.

## Source layout
| File | Role |
|------|------|
| `cpu.c/.h` | CPU state, `cpu_step()` (fetch-decode-execute), trace, register dump |
| `decode.c/.h` | Splits an instruction into fields and builds the I/S/B/U/J immediates |
| `execute.c/.h` | Performs each instruction |
| `memory.c/.h` | RAM, little-endian access, bounds check, UART hook |
| `uart.c/.h` | Memory-mapped character output |
| `loader.c/.h` | ELF32 / raw binary loader |
| `debugger.c/.h` | Interactive step/breakpoint debugger |
| `stats.c/.h` | Instruction counts per type |
| `main.c` | Command-line parsing |

## Possible extensions
Cache model with hit-rate report, interrupts/CSRs, pipeline model for cycle counts, compare
against Spike/QEMU traces.
