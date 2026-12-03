public class TesteJVM {

    // 1. Teste de Variáveis Estáticas (getstatic, putstatic)
    static int contadorGlobal = 10;

    // 2. Teste de Atributos de Instância (getfield, putfield)
    int valorInstancia;

    public TesteJVM(int inicial) {
        this.valorInstancia = inicial;
    }

    public int somarComInstancia(int x) {
        return this.valorInstancia + x;
    }

    // 3. Teste de Recursão e Pilha de Frames (invokestatic, ireturn)
    public static int fatorial(int n) {
        if (n <= 1) {
            return 1;
        }
        return n * fatorial(n - 1);
    }

    public static void main(String[] args) {
        // --- BLOCO 1: Aritmética Básica e Pilha de Operandos ---
        // Testa: iconst, bipush, istore, iload, iadd, isub, imul, idiv, irem
        int a = 15;
        int b = 4;
        int soma = a + b;          // 19
        int sub = a - b;           // 11
        int mult = a * b;          // 60
        int div = a / b;           // 3
        int resto = a % b;         // 3

        // --- BLOCO 2: Controle de Fluxo e Loops ---
        // Testa: if_icmpge, goto, iinc
        int acumulador = 0;
        for (int i = 1; i <= 5; i++) {
            acumulador += i;       // 15
        }

        // --- BLOCO 3: Chamada de Métodos Estáticos e Recursão ---
        // Testa: invokestatic, criação e destruição de frames
        int fat = fatorial(5);     // 120

        // --- BLOCO 4: Arrays Unidimensionais ---
        // Testa: newarray, iastore, iaload, arraylength
        int[] vetor = new int[3];
        vetor[0] = 10;
        vetor[1] = 20;
        vetor[2] = 30;
        int somaVetor = vetor[0] + vetor[1] + vetor[2]; // 60

        // --- BLOCO 5: Orientação a Objetos ---
        // Testa: new, dup, invokespecial (<init>), invokevirtual
        TesteJVM obj = new TesteJVM(50);
        int resObj = obj.somarComInstancia(25); // 75

        // --- BLOCO 6: Saída (Sem usar concatenação '+' para evitar StringBuilder) ---
        // Testa: getstatic (System.out), invokevirtual (PrintStream.println)
        System.out.println(soma);       // Esperado: 19
        System.out.println(sub);        // Esperado: 11
        System.out.println(mult);       // Esperado: 60
        System.out.println(div);        // Esperado: 3
        System.out.println(resto);      // Esperado: 3
        System.out.println(acumulador); // Esperado: 15
        System.out.println(fat);        // Esperado: 120
        System.out.println(somaVetor);  // Esperado: 60
        System.out.println(resObj);     // Esperado: 75
        System.out.println(contadorGlobal); // Esperado: 10
    }
}
