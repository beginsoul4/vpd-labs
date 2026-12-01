.section .rodata
message:
    .asciz "Hello to 304 from Pavel, number 19, group М3О-104БВ-26!"

.text
.globl main
.type main, @function
.extern puts
main:
    subq $8, %rsp              # as asm/assembler.s -o asm/assembler.o.
    leaq message(%rip), %rdi   # gcc asm/assembler.o -o asm/assembler
    call puts@PLT
    addq $8, %rsp
    xorl %eax, %eax            # ./asm/assembler
    ret
.size main, .-main

.section .note.GNU-stack,"",@progbits
