#include "check.h"
    .section .text.init
    .globl _start
_start:
    li   t0, 0x80000
    li   t1, 0x8070F0A1               # bytes in memory: A1 F0 70 80
    sw   t1, 0(t0)
    lbu  t2, 0(t0);  CHECK t2, 0xA1
    lb   t2, 0(t0);  CHECK t2, -95    # sign-extended
    lhu  t2, 2(t0);  CHECK t2, 0x8070
    lh   t2, 2(t0);  CHECK t2, -32656 # sign-extended
    lw   t2, 0(t0);  CHECK t2, 0x8070F0A1
    li   t3, 0x55
    sb   t3, 1(t0)
    lw   t2, 0(t0);  CHECK t2, 0x807055A1
    li   t3, 0x1234
    sh   t3, 2(t0)
    lw   t2, 0(t0);  CHECK t2, 0x123455A1
    j    pass
    FINISH
