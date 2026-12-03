public class TA3 {
    public static void main(String[] args) {
        // 1. Aritmética inteira e precedência (iadd, isub, imul, idiv, irem, ineg)
        int a = 25;
        int b = 4;
        int expr = -((a + b) * 2 - (a / b) + (a % b)); // -((29 * 2) - 6 + 1) = -53
        System.out.println("=>ARITMETICA_INT<=");
        System.out.println(expr);

        // 2. Operações bitwise e deslocamento (ishl, ishr, iushr, iand, ior, ixor, iinc)
        int mask = 0x0F;
        int bits = ((mask << 4) | 0x0A) ^ 0xFF; // (0xF0 | 0x0A) ^ 0xFF = 0xFA ^ 0xFF = 5
        bits++; // testa opcode iinc (0x84) -> 6
        System.out.println("=>BITWISE_IINC<=");
        System.out.println(bits);

        // 3. Controle de fluxo: loop e condicional (if_icmpge, ifeq, goto)
        int somaPares = 0;
        for (int i = 1; i <= 10; i++) {
            if (i % 2 == 0) {
                somaPares += i; // 2 + 4 + 6 + 8 + 10 = 30
            }
        }
        System.out.println("=>LOOP_IF<=");
        System.out.println(somaPares);

        // 4. Invocação de método estático e recursão (invokestatic, ireturn, novos frames)
        int fat = fatorial(5); // 120
        System.out.println("=>RECURSAO_FAT5<=");
        System.out.println(fat);

        // 5. Conversões de tipo primitivas (i2d, dadd, d2i) e concatenação final
        double d = (double) a / (double) b; // 6.25
        int truncado = (int) (d * 10);      // 62
        System.out.println("=>CAST_CONCAT=" + truncado);
    }

    public static int fatorial(int n) {
        if (n <= 1) {
            return 1;
        }
        return n * fatorial(n - 1);
    }
}

