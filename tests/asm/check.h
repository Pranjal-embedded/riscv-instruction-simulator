/* CHECK reg, value: jump to 'fail' if reg != value (uses t6 as scratch) */
.macro CHECK reg, val
    li   t6, \val
    bne  \reg, t6, fail
.endm
.macro FINISH
pass:
    li   a0, 0
    ecall
fail:
    li   a0, 1
    ecall
.endm
