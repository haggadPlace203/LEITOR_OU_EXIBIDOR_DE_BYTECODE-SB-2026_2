section .data
    arq_entrada db "entrada.txt", 0
    arq_saida   db "saida.txt", 0

    XOR_KEY     equ 0x5A        ; Chave fixa de 1 byte (01011010 em binario)

    msg_ok      db "Cifra XOR aplicada com sucesso em 'saida.txt'.", 10
    len_ok      equ $ - msg_ok

    msg_err_in  db "Erro: nao foi possivel abrir 'entrada.txt'.", 10
    len_err_in  equ $ - msg_err_in

    msg_err_out db "Erro: nao foi possivel criar 'saida.txt'.", 10
    len_err_out equ $ - msg_err_out

    msg_err_io  db "Erro durante leitura ou escrita do arquivo.", 10
    len_err_io  equ $ - msg_err_io

section .bss
    BUFFER_SIZE equ 4096
    buffer      resb BUFFER_SIZE

section .text
    global _start

_start:
    ; 1) Abrir arquivo de entrada (sys_open: rax = 2)
    mov rax, 2
    mov rdi, arq_entrada
    mov rsi, 0                  ; O_RDONLY
    xor rdx, rdx
    syscall

    cmp rax, 0
    jl .erro_entrada
    mov r12, rax                ; r12 = fd_entrada

    ; 2) Criar/abrir arquivo de saida (sys_open: rax = 2)
    mov rax, 2
    mov rdi, arq_saida
    mov rsi, 0x241              ; O_WRONLY (1) | O_CREAT (64) | O_TRUNC (512)
    mov rdx, 0644o              ; permissoes rw-r--r-- em octal
    syscall

    cmp rax, 0
    jl .erro_saida
    mov r13, rax                ; r13 = fd_saida

; 3) Loop de leitura em blocos -> cifra XOR -> gravacao
.loop_leitura:
    mov rax, 0                  ; sys_read
    mov rdi, r12                ; fd_entrada
    mov rsi, buffer             ; endereco do buffer na RAM
    mov rdx, BUFFER_SIZE        ; limite maximo (4096 bytes)
    syscall

    cmp rax, 0
    je .concluido               ; 0 = EOF (fim do arquivo)
    jl .erro_io                 ; negativo = erro de leitura

    mov r14, rax                ; r14 = quantidade real de bytes lidos

    ; Aplica a cifra XOR in-place no bloco carregado
    mov rdi, buffer
    mov rsi, r14
    call aplicar_filtro_xor

    ; Grava o bloco cifrado em saida.txt (sys_write: rax = 1)
    mov rax, 1                  ; sys_write
    mov rdi, r13                ; fd_saida
    mov rsi, buffer
    mov rdx, r14                ; grava exatamente a quantidade lida
    syscall

    cmp rax, 0
    jl .erro_io

    jmp .loop_leitura

.concluido:
    ; 4) Fechar descritores de arquivo (sys_close: rax = 3)
    mov rax, 3
    mov rdi, r12
    syscall

    mov rax, 3
    mov rdi, r13
    syscall

    ; Informar sucesso no stdout (fd = 1)
    mov rax, 1
    mov rdi, 1
    mov rsi, msg_ok
    mov rdx, len_ok
    syscall

    ; Encerrar processo com codigo 0 (sys_exit: rax = 60)
    mov rax, 60
    xor rdi, rdi
    syscall

; --- Tratamento de erros (escreve em stderr, fd = 2) ---
.erro_entrada:
    mov rsi, msg_err_in
    mov rdx, len_err_in
    jmp .imprimir_erro

.erro_saida:
    mov rax, 3                  ; fecha fd_entrada ja aberto
    mov rdi, r12
    syscall
    mov rsi, msg_err_out
    mov rdx, len_err_out
    jmp .imprimir_erro

.erro_io:
    mov rax, 3                  ; fecha fd_entrada
    mov rdi, r12
    syscall
    mov rax, 3                  ; fecha fd_saida
    mov rdi, r13
    syscall
    mov rsi, msg_err_io
    mov rdx, len_err_io

.imprimir_erro:
    mov rax, 1                  ; sys_write
    mov rdi, 2                  ; stderr
    syscall

    mov rax, 60                 ; sys_exit
    mov rdi, 1                  ; codigo de erro 1
    syscall

;---------------------------------------------------------------------
; Sub-rotina local: aplicar_filtro_xor
;   Entrada: rdi = ponteiro do buffer | rsi = numero de bytes validos
;---------------------------------------------------------------------
aplicar_filtro_xor:
    xor rcx, rcx                ; i = 0

.loop:
    cmp rcx, rsi                ; i >= len?
    jge .fim
    xor byte [rdi + rcx], XOR_KEY
    inc rcx
    jmp .loop

.fim:
    ret
