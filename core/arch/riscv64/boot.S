.section .text

.global _start

# a0 - hart id, a1 - dtb pointer

_start:
    la sp, __stack_top
    beqz a0, _start_hart
_stall_hart:
    wfi
    j _stall_hart
_start_hart:
    la t0, __bss_start
    la t1, __bss_end
_bss_clear_loop:
    sb zero, 0(t0)
    beq t0, t1, _call_kernel
    addi t0, t0, 1
    j _bss_clear_loop
_call_kernel:
    mv t0, a0
    mv a0, a1
    mv a1, t0
    tail kernel_start
    j _stall_hart