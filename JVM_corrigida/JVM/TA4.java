public class TA4 {
    static class Contador {
        int valor;
        long acumulado;

        Contador(int v, long a) {
            this.valor = v;
            this.acumulado = a;
        }
    }

    public static void main(String[] args) {
        // 1. Long (64 bits - 2 slots) e lcmp
        long base = 100000L;
        long delta = 25000L;
        long totalLong = (base + delta) * 2L - (base / 5L); // 250000 - 20000 = 230000
        int cmpLong = (totalLong > 200000L) ? 1 : ((totalLong == 200000L) ? 0 : -1);
        System.out.println("=>LONG_64<=");
        System.out.println(totalLong);
        System.out.println(cmpLong);

        // 2. Double, float e comparacoes
        double x = 7.5;
        double y = 2.5;
        double resD = (x * y) + (x / y); // 18.75 + 3.0 = 21.75
        int parteInt = (int) resD;       // 21
        float f = 1.5f;
        int cmpFloat = (f < 2.0f) ? -1 : 1;
        System.out.println("=>FLOAT_DOUBLE<=");
        System.out.println(parteInt);
        System.out.println(cmpFloat);

        // 3. tableswitch (faixa) e lookupswitch (valores esparsos)
        int sw1 = testarTableSwitch(2); // esperado: 200
        int sw2 = testarTableSwitch(9); // esperado: -1 (default)
        int lk1 = testarLookupSwitch(50); // esperado: 500
        int lk2 = testarLookupSwitch(12); // esperado: -99 (default)
        System.out.println("=>SWITCHES<=");
        System.out.println(sw1);
        System.out.println(sw2);
        System.out.println(lk1);
        System.out.println(lk2);

        // 4. Instancias e campos (new, invokespecial, putfield, getfield)
        Contador c = new Contador(10, 500L);
        c.valor = c.valor + 15; // 25
        System.out.println("=>OBJ_FIELDS<=");
        System.out.println(c.valor);

        // 5. Arrays e instanceof / checkcast
        int[] nums = new int[4];
        nums[0] = 3;
        nums[1] = 7;
        nums[2] = 11;
        nums[3] = 19;
        int somaArr = nums[0] + nums[1] + nums[2] + nums[3]; // 40
        int ehContador = (c instanceof Contador) ? 1 : 0;
        Contador castC = (Contador) c;
        System.out.println("=>ARRAYS_CAST<=");
        System.out.println(somaArr);
        System.out.println(nums.length);
        System.out.println(ehContador);
        System.out.println(castC.valor);

        // 6. Dois StringBuilder em sequencia para testar isolamento de buffer
        StringBuilder sb1 = new StringBuilder();
        sb1.append("OK=").append(true).append('|').append(somaArr);
        System.out.println(sb1.toString());

        StringBuilder sb2 = new StringBuilder();
        sb2.append("FINAL=").append(parteInt + sw1); // 21 + 200 = 221
        System.out.println(sb2.toString());
    }

    public static int testarTableSwitch(int k) {
        switch (k) {
            case 1:
                return 100;
            case 2:
                return 200;
            case 3:
                return 300;
            default:
                return -1;
        }
    }

    public static int testarLookupSwitch(int k) {
        switch (k) {
            case 10:
                return 100;
            case 50:
                return 500;
            case 100:
                return 1000;
            default:
                return -99;
        }
    }
}