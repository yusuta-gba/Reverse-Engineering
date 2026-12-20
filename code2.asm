section .text
    global _start

_start:
    ; 1. Save all general-purpose registers and flags
    pushfq
    push rax
    push rbx
    push rcx
    push rdx
    push rsi
    push rdi
    push rbp
    push r8
    push r9
    push r10
    push r11
    push r12
    push r13
    push r14
    push r15

    ; --- YOUR INJECTED CODE HERE ---
    ; Avoid overwriting memory at or above original rsp!
    ; If you need local stack space, sub rsp, <bytes> and add rsp, <bytes> before restoring.

    ; 2. Restore everything in exact reverse order
    pop r15
    pop r14
    pop r13
    pop r12
    pop r11
    pop r10
    pop r9
    pop r8
    pop rbp
    pop rdi
    pop rsi
    pop rdx
    pop rcx
    pop rbx
    pop rax
    popfq

