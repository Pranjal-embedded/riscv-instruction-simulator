# Startup code: set stack, clear .bss, call main, halt with main's return value in a0.
    .section .text.init
    .globl _start
_start:
    la   sp, _stack_top
    la   t0, __bss_start
    la   t1, __bss_end
1:  bgeu t0, t1, 2f
    sw   zero, 0(t0)
    addi t0, t0, 4
    j    1b
2:  call main
    ecall                  # simulator halts; exit code = a0
3:  j    3b
