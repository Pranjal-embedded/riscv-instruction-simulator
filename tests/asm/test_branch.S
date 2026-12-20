#include "check.h"
    .section .text.init
    .globl _start
_start:
    li   t0, 0
    li   t1, 1
    li   t2, 11
1:  add  t0, t0, t1
    addi t1, t1, 1
    blt  t1, t2, 1b
    CHECK t0, 55                      # sum 1..10

    li   t3, -1
    li   t4, 1
    blt  t3, t4, 2f;   j fail         # signed:   -1 < 1
2:  bltu t4, t3, 3f;   j fail         # unsigned: 1 < 0xFFFFFFFF
3:  bge  t4, t3, 4f;   j fail
4:  bgeu t3, t4, 5f;   j fail
5:  beq  t4, t4, 6f;   j fail
6:  bne  t4, t3, 7f;   j fail
7:  jal  ra, func1
    CHECK a1, 42
    la   t5, func2
    jalr ra, 0(t5)
    CHECK a2, 7
    j    pass

func1: li a1, 42
       ret
func2: li a2, 7
       ret
    FINISH
