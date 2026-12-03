public class TA2 {
    public static void main(String[] args) {
        // 1. Testes diretos de overload (invokevirtual com descritores diferentes)
        System.out.println("=>SAIDA_STRING<=");      // (Ljava/lang/String;)V
        System.out.println(15);                      // (I)V  -> int
        System.out.println(10000000000L);            // (J)V  -> long (ocupa 2 slots na pilha!)
        System.out.println(1.5f);                    // (F)V  -> float
        System.out.println(1.1);                     // (D)V  -> double (ocupa 2 slots na pilha!)
        System.out.println(true);                    // (Z)V  -> boolean
        System.out.println('A');                     // (C)V  -> char
        System.out.println();                        // ()V   -> vazio (só quebra de linha)

        // 2. Teste de print sem quebra de linha (para validar sua flag nl)
        System.out.print("=>SEM_QUEBRA:");
        System.out.println("OK<=");

        // 3. Teste de concatenação (gera StringBuilder no Java 8 ou invokedynamic no Java 9+)
        int x = 42;
        System.out.println("=>CONCAT<=" + x);
    }
}
