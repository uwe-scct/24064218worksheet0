
%include "asm_io.inc"

segment .data
    msg_name db "What is your name? ", 0
    msg_number db "How many times? ", 0
    msg_welcome db "Welcome ", 0
    msg_end db "!", 0
    msg_small db "Error: Number is too small.", 0
    msg_large db "Error: Number is too large.", 0

segment .bss
    name_buffer resb 32
    name_length resd 1
    number resd 1
    remaining resd 1

segment .text
    global asm_main

asm_main:
    pusha

    mov eax, msg_name
    call print_string

    mov dword [name_length], 0

read_name:
    call read_char

    cmp al, 10
    je name_done

    cmp al, 13
    je name_done

    cmp dword [name_length], 31
    jae read_name

    mov ebx, [name_length]
    mov [name_buffer + ebx], al
    inc dword [name_length]
    jmp read_name

name_done:
    mov ebx, [name_length]
    mov byte [name_buffer + ebx], 0

    ; Ask how many times to print the message
    mov eax, msg_number
    call print_string
    call read_int
    mov [number], eax

    ; Check whether the number is too small
    cmp eax, 50
    jle too_small

    ; Check whether the number is too large
    cmp eax, 100
    jge too_large

    ; Set the number of repetitions
    mov eax, [number]
    mov [remaining], eax

welcome_loop:
    ; Print Welcome
    mov eax, msg_welcome
    call print_string

    ; Print the user's name
    mov eax, name_buffer
    call print_string

    ; Print !
    mov eax, msg_end
    call print_string
    call print_nl

    ; Reduce the remaining count
    dec dword [remaining]
    cmp dword [remaining], 0
    jg welcome_loop

    jmp finish

too_small:
    mov eax, msg_small
    call print_string
    call print_nl
    jmp finish

too_large:
    mov eax, msg_large
    call print_string
    call print_nl

finish:
    popa
    mov eax, 0
    ret
