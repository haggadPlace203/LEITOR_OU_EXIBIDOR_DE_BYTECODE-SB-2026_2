%macro FOR 5
	%push for_ctx
	mov %1, %2
%$inicio:
	cmp %1,%4
	%ifidn %3, <
		jge %$fim
	%elifidn %3, <=
		jg %$fim
	%elifidn %3, >
		jle %$fim
	%elifidn %3, >=
		jl %$fim
	%elifidn %3, ==
		jne %$fim
	%elifidn %3, !=
		je %$fim
	%else
		%error "Operador invalido na macro FOR. Use: <, <=, >, >=, == ou !="
	%endif
	%xdefine %$reg %1
	%xdefine%$passo_val %5
%endmacro

%macro BREAK 0
	%ifnctx for_ctx
		%error "BREAK utilizado fora de um bloco FOR"
	%endif
	jmp %$fim
%endmacro


%macro CONTINUE 0
	%ifnctx for_ctx
		%error "CONTINUE utilizado fora de um bloco FOR"
	%endif
	jmp %$passo
%endmacro 


%macro ENDFOR 0
	%ifnctx for_ctx
		%error "ENDFOR sem um  FOR correspondente"
	%endif
%$passo:
	add %$reg, %$passo_val
	jmp %$inicio
%$fim:
	%pop
%endmacro
