%include "for_macros.inc"

section .data
    msg1 db "1) Crescente (0 a 4): "
    len1 equ $ - msg1

    msg2 db 10, "2) Decrescente (8 a 0, passo -2): "
    len2 equ $ - msg2

    msg3 db 10, "3) CONTINUE em 3 e BREAK em 6: "
    len3 equ $ - msg3

    msg4 db 10, "4) Lacos aninhados (3x3):", 10
    len4 equ $ - msg4

    msg5 db "5) Condicao falsa (nao deve imprimir X): "
    len5 equ $ - msg5

    msg_ok db "(ok)", 10
    len_ok equ $ - msg_ok

section .bss
    char_buf resb 1

section .text
    global _start

_start:
; --- Teste 1: Laco crescente simples ---
teste1:
    mov rsi, msg1
    mov rdx, len1
    call print_str

    FOR r12, 0, <, 5, 1
        mov rax, r12
        add al, '0'
        call print_char
        mov al, ' '
        call print_char
    ENDFOR

; --- Teste 2: Laco decrescente com passo negativo ---
teste2:
    mov rsi, msg2
    mov rdx, len2
    call print_str

    FOR r12, 8, >=, 0, -2
        mov rax, r12
        add al, '0'
        call print_char
        mov al, ' '
        call print_char
    ENDFOR

; --- Teste 3: Uso de CONTINUE e BREAK ---
teste3:
    mov rsi, msg3
    mov rdx, len3
    call print_str

    FOR r12, 0, <, 9, 1
        cmp r12, 3
        jne .nao_pula
        CONTINUE
    .nao_pula:
        cmp r12, 6
        jne .nao_para
        BREAK
    .nao_para:
        mov rax, r12
        add al, '0'
        call print_char
        mov al, ' '
        call print_char
    ENDFOR

; --- Teste 4: Lacos aninhados (pilha de contexto %push/%pop) ---
teste4:
    mov rsi, msg4
    mov rdx, len4
    call print_str

    FOR r12, 1, <=, 3, 1
        FOR r13, 1, <=, 3, 1
            mov rax, r12
            add al, '0'
            call print_char

            mov rax, r13
            add al, '0'
            call print_char

            mov al, ' '
            call print_char
        ENDFOR
        mov al, 10
        call print_char
    ENDFOR

; --- Teste 5: Condicao inicialmente falsa (0 iteracoes) ---
teste5:
    mov rsi, msg5
    mov rdx, len5
    call print_str

    FOR r12, 10, <, 5, 1
        mov al, 'X'
        call print_char
    ENDFOR

    mov rsi, msg_ok
    mov rdx, len_ok
    call print_str

    ; Encerrar programa (sys_exit - Linux 64 bits)
    mov rax, 60
    xor rdi, rdi
    syscall

; --------------------------------
; Sub-rotinas auxiliares de saida
; --------------------------------
print_str:
    push rax
    push rdi
    push rcx
    push r11
    mov rax, 1              ; sys_write
    mov rdi, 1              ; stdout
    syscall
    pop r11
    pop rcx
    pop rdi
    pop rax
    ret

print_char:
    push rax
    push rdi
    push rsi
    push rdx
    push rcx
    push r11
    mov [char_buf], al
    mov rax, 1              ; sys_write
    mov rdi, 1              ; stdout
    mov rsi, char_buf
    mov rdx, 1
    syscall
    pop r11
    pop rcx
    pop rdx
    pop rsi
    pop rdi
    pop rax
    ret
