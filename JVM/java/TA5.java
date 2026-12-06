public class TA5 {
    static class Base {
        int id;

        Base(int id) {
            this.id = id;
        }

        int calcular(int x) {
            return x + id;
        }
    }

    static class Derivada extends Base {
        long fator;

        Derivada(int id, long fator) {
            super(id);
            this.fator = fator;
        }

        @Override
        int calcular(int x) {
            return (int) ((x + id) * fator);
        }
    }

    public static void main(String[] args) {
        // 1. Recursao com frames separados (fatorial de 5 = 120)
        int fat = fatorial(5);
        System.out.println("=>RECURSAO<=");
        System.out.println(fat);

        // 2. Heranca e despacho virtual (invokevirtual)
        Base b1 = new Base(10);
        Base b2 = new Derivada(10, 3L);
        System.out.println("=>HERANCA_VIRTUAL<=");
        System.out.println(b1.calcular(5)); // 15
        System.out.println(b2.calcular(5)); // (5 + 10) * 3 = 45

        // 3. Array de referencias (anewarray, aastore, aaload)
        Base[] itens = new Base[2];
        itens[0] = b1;
        itens[1] = b2;
        int somaPolimorfica = itens[0].calcular(2) + itens[1].calcular(2); // (2+10) + ((2+10)*3) = 12 + 36 = 48
        System.out.println("=>ARRAY_OBJETOS<=");
        System.out.println(itens.length);
        System.out.println(somaPolimorfica);

        // 4. checkcast valido
        Derivada dOk = (Derivada) b2;
        System.out.println("=>CHECKCAST_OK<=");
        System.out.println(dOk.calcular(1)); // (1 + 10) * 3 = 33

        // 5. checkcast invalido (deve falhar/lancar excecao se b1 nao e Derivada)
        // Descomente quando quiser testar a falha de cast:
        // Derivada dFalha = (Derivada) b1;
        // System.out.println(dFalha.id);

        // 6. Combina double, long e StringBuilder
        double peso = 2.5;
        long passos = 40L;
        double energia = peso * passos; // 100.0
        StringBuilder sb = new StringBuilder();
        sb.append("RES=").append(fat).append('|').append(somaPolimorfica).append('|').append((int) energia);
        System.out.println("=>RESUMO<=");
        System.out.println(sb.toString());
    }

    public static int fatorial(int n) {
        if (n <= 1) {
            return 1;
        }
        return n * fatorial(n - 1);
    }
}