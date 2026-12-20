#include "check.h"
    .section .text.init
    .globl _start
_start:
    li   t0, 7
    li   t1, 5
    add  t2, t0, t1;   CHECK t2, 12
    sub  t2, t0, t1;   CHECK t2, 2
    and  t2, t0, t1;   CHECK t2, 5
    or   t2, t0, t1;   CHECK t2, 7
    xor  t2, t0, t1;   CHECK t2, 2
    slli t2, t1, 3;    CHECK t2, 40
    li   t3, -8
    srai t4, t3, 1;    CHECK t4, -4
    srli t4, t3, 28;   CHECK t4, 15
    sra  t4, t3, t1;   CHECK t4, -1
    slt  t4, t3, t0;   CHECK t4, 1
    sltu t4, t3, t0;   CHECK t4, 0
    slti t4, t3, 0;    CHECK t4, 1
    lui  t4, 0x12345;  CHECK t4, 0x12345000
    auipc t4, 0                       # t4 = address of this instruction
    addi zero, zero, 9;  CHECK zero, 0   # x0 must stay 0
    mul  t2, t0, t1;   CHECK t2, 35
    div  t2, t0, t1;   CHECK t2, 1
    rem  t2, t0, t1;   CHECK t2, 2
    li   t3, -7
    div  t2, t3, t1;   CHECK t2, -1
    rem  t2, t3, t1;   CHECK t2, -2
    li   t3, 0x10000
    mulhu t2, t3, t3;  CHECK t2, 1
    div  t2, t0, zero; CHECK t2, -1      # divide by zero -> all ones
    j    pass
    FINISH
