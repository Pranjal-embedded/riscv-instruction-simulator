# Design notes

- x0: writes are ignored in execute(); cpu_step also forces regs[0]=0.
- Memory is a flat byte array, little-endian; misaligned accesses are allowed.
- Branch/jump targets are computed from the PC of the current instruction.
- ecall and ebreak halt the simulator; illegal opcodes stop with an error and PC.
