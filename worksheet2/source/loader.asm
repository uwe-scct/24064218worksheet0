
global loader
extern kmain

MAGIC_NUMBER equ 0x1BADB002
FLAGS        equ 0x0
CHECKSUM     equ -MAGIC_NUMBER

section .text

align 4

dd MAGIC_NUMBER
dd FLAGS
dd CHECKSUM

loader:

    cli

    mov esp, stack_top
    and esp, 0xFFFFFFF0

    xor ebp, ebp

    call kmain

.hang:
    hlt
    jmp .hang

section .bss

align 16

stack_bottom:
    resb 16384

stack_top:

 