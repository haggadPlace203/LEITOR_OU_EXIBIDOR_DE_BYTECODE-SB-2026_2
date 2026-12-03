%line 24+1 for_macros.inc

%line 31+1 for_macros.inc


%line 39+1 for_macros.inc


%line 2+1 teste_for.asm

[section .data]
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

[section .bss]
 char_buf resb 1

[section .text]
[global _start]

_start:

teste1:
 mov rsi, msg1
 mov rdx, len1
 call print_str

 mov r12, 0
%line 35+0 teste_for.asm
..@5.inicio:
 cmp r12,5
 jge ..@5.fim
%line 36+1 teste_for.asm
 mov rax, r12
 add al, '0'
 call print_char
 mov al, ' '
 call print_char
..@5.passo:
%line 41+0 teste_for.asm
 add r12, 1
 jmp ..@5.inicio
..@5.fim:
%line 42+1 teste_for.asm


teste2:
 mov rsi, msg2
 mov rdx, len2
 call print_str

 mov r12, 8
%line 49+0 teste_for.asm
..@8.inicio:
 cmp r12,0
 jl ..@8.fim
%line 50+1 teste_for.asm
 mov rax, r12
 add al, '0'
 call print_char
 mov al, ' '
 call print_char
..@8.passo:
%line 55+0 teste_for.asm
 add r12, -2
 jmp ..@8.inicio
..@8.fim:
%line 56+1 teste_for.asm


teste3:
 mov rsi, msg3
 mov rdx, len3
 call print_str

 mov r12, 0
%line 63+0 teste_for.asm
..@11.inicio:
 cmp r12,9
 jge ..@11.fim
%line 64+1 teste_for.asm
 cmp r12, 3
 jne .nao_pula
 jmp ..@11.passo
 .nao_pula:
 cmp r12, 6
 jne .nao_para
 jmp ..@11.fim
 .nao_para:
 mov rax, r12
 add al, '0'
 call print_char
 mov al, ' '
 call print_char
..@11.passo:
%line 77+0 teste_for.asm
 add r12, 1
 jmp ..@11.inicio
..@11.fim:
%line 78+1 teste_for.asm


teste4:
 mov rsi, msg4
 mov rdx, len4
 call print_str

 mov r12, 1
%line 85+0 teste_for.asm
..@16.inicio:
 cmp r12,3
 jg ..@16.fim
%line 86+1 teste_for.asm
 mov r13, 1
%line 86+0 teste_for.asm
..@18.inicio:
 cmp r13,3
 jg ..@18.fim
%line 87+1 teste_for.asm
 mov rax, r12
 add al, '0'
 call print_char

 mov rax, r13
 add al, '0'
 call print_char

 mov al, ' '
 call print_char
..@18.passo:
%line 97+0 teste_for.asm
 add r13, 1
 jmp ..@18.inicio
..@18.fim:
%line 98+1 teste_for.asm
 mov al, 10
 call print_char
..@16.passo:
%line 100+0 teste_for.asm
 add r12, 1
 jmp ..@16.inicio
..@16.fim:
%line 101+1 teste_for.asm


teste5:
 mov rsi, msg5
 mov rdx, len5
 call print_str

 mov r12, 10
%line 108+0 teste_for.asm
..@22.inicio:
 cmp r12,5
 jge ..@22.fim
%line 109+1 teste_for.asm
 mov al, 'X'
 call print_char
..@22.passo:
%line 111+0 teste_for.asm
 add r12, 1
 jmp ..@22.inicio
..@22.fim:
%line 112+1 teste_for.asm

 mov rsi, msg_ok
 mov rdx, len_ok
 call print_str


 mov rax, 60
 xor rdi, rdi
 syscall




print_str:
 push rax
 push rdi
 push rcx
 push r11
 mov rax, 1
 mov rdi, 1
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
 mov rax, 1
 mov rdi, 1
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
