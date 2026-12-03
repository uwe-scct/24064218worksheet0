
%include "asm_io.inc"

segment .bss
    array resd 100

segment .text
    global asm_main

asm_main:
    pusha

    mov ecx, 100
    mov eax, 1
    mov edi, array

initialise_loop:
    mov [edi], eax
    add edi, 4
    inc eax
    loop initialise_loop

    mov ecx, 100
    mov esi, array
    xor eax, eax

sum_loop:
    add eax, [esi]
    add esi, 4
    loop sum_loop

    ; Display the result
    call print_int
    call print_nl

    popa
    mov eax, 0
    ret
