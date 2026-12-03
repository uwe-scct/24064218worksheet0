
%include "asm_io.inc"

segment .data
    msg_start db "Enter starting number: ", 0
    msg_end db "Enter ending number: ", 0
    msg_result db "The sum is: ", 0
    msg_error db "Error: Invalid range.", 0

segment .bss
    array resd 100
    start_num resd 1
    end_num resd 1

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

    mov eax, msg_start
    call print_string
    call read_int
    mov [start_num], eax

    cmp eax, 1
    jl invalid_range

    cmp eax, 100
    jg invalid_range

    mov eax, msg_end
    call print_string
    call read_int
    mov [end_num], eax

    cmp eax, 1
    jl invalid_range

    cmp eax, 100
    jg invalid_range

    cmp eax, [start_num]
    jl invalid_range

    mov esi, array
    mov eax, [start_num]
    dec eax
    shl eax, 2
    add esi, eax

    mov ecx, [end_num]
    sub ecx, [start_num]
    inc ecx

    ; Calculate sum
    xor eax, eax

sum_loop:
    add eax, [esi]
    add esi, 4
    loop sum_loop

    ; Display result
    push eax
    mov eax, msg_result
    call print_string
    pop eax
    call print_int
    call print_nl

    jmp finish

invalid_range:
    mov eax, msg_error
    call print_string
    call print_nl

finish:
    popa
    mov eax, 0
    ret
