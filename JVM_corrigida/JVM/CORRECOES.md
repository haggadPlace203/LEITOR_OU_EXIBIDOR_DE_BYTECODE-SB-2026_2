# Correções feitas na JVM (06/12/2026)

## Compilar (Windows, MinGW)

    g++ -std=c++11 -O2 -static main.cpp -o main.exe

## Executar

    main.exe TA4.class            (com constant pool e rastreio, como antes)
    main.exe --limpo TA4.class    (somente a saída do programa Java)

## Testar

    cd TESTES
    python rodar_testes.py

## O que mudou

| Arquivo | Mudança |
|---|---|
| `METODOS.h` | Reescrito. Heap única para objetos, arrays, textos e exceções (sai o vetor de 256 posições); hierarquia de classes; campos `static` e `<clinit>`. |
| `NATIVOS.h` | Novo. `Object`, `String`, `StringBuilder`, `Math`, `System.out`, exceções, enum e classes como `Integer`, em C++. |
| `BYTECODE.h` | Arrays, `ldc` de String, campos, chamadas de método, `new`, `athrow`, `checkcast`, `instanceof`, `invokedynamic` (concatenação), divisão e conversões. |
| `main.cpp` | Laço de execução com pilha de frames própria, `try/catch`, `StackOverflowError`, volta para decimal após o rastreio, opção `--limpo`. |
| `LIGADOR.h` | Busca de classes em pacotes e opção de saída limpa. |
| `CARREGADOR.h` | Aceita as tags 17, 19 e 20 do constant pool. |

## O que ainda NÃO é suportado

- Lambdas e referências a método (`->`, `::`).
- Biblioteca do Java fora do básico: `ArrayList`, `HashMap`, `Scanner`, `Arrays`, `String.format`, `split` etc.
- Threads.
- Não há coletor de lixo: programas que criam milhões de objetos terminam com `OutOfMemoryError`.
- Recursão limitada a 10.000 chamadas.
- O código impresso para objetos sem `toString()` (`Classe@1a`) difere do Java.
- Erros não capturados mostram só a primeira linha, sem o rastro de pilha.
