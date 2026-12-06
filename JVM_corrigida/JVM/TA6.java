public class TA6 {
    static int contadorGlobal = 10;

    static class Nivel1 {
        int valor = 100;

        int operar(int x) {
            return x + valor;
        }

        int lerCampoNivel1() {
            return this.valor;
        }
    }

    static class Nivel2 extends Nivel1 {
        int valor = 200; // oculta (shadowing) Nivel1.valor

        @Override
        int operar(int x) {
            return super.operar(x) + valor; // (x + 100) + 200
        }
    }

    static class Nivel3 extends Nivel2 {
        long bonus;

        Nivel3(long bonus) {
            this.bonus = bonus;
        }

        @Override
        int operar(int x) {
            return super.operar(x) + (int) bonus;
        }
    }

    static int dispararErro(boolean lancar) {
        if (lancar) {
            throw new RuntimeException("FALHA_INTENCIONAL");
        }
        return 77;
    }

    static int testarTryCatch(boolean lancar) {
        int estado = 0;
        try {
            estado = 10;
            int r = dispararErro(lancar);
            estado = estado + r;
        } catch (RuntimeException ex) {
            estado = estado + 50; // 10 + 50 = 60 se lancou
        } finally {
            estado = estado + 5;  // executa sempre: 65 se erro, 92 se ok
        }
        return estado;
    }

    public static void main(String[] args) {
        // 1. Campos estaticos (<clinit>), iinc e l2d
        putStaticTest(25);
        long passos = 120L;
        double ganho = (double) passos * 1.5; // 180.0
        System.out.println("=>STATIC_L2D<=");
        System.out.println(contadorGlobal); // 35
        System.out.println((int) ganho);    // 180

        // 2. 3 niveis de heranca + shadowing de campo + super.operar
        Nivel3 n3 = new Nivel3(30L);
        Nivel1 refN1 = n3;
        System.out.println("=>HERANCA_3_NIVEIS<=");
        System.out.println(refN1.operar(5));      // (5 + 100) + 200 + 30 = 335
        System.out.println(refN1.lerCampoNivel1()); // 100 (nao 200 nem 335)
        System.out.println(n3.valor);             // 200

        // 3. try / catch / finally com e sem excecao
        int rErro = testarTryCatch(true);  // 10 -> throw -> +50 (60) -> finally +5 = 65
        int rOk = testarTryCatch(false);  // 10 -> +77 (87) -> finally +5 = 92
        System.out.println("=>TRY_CATCH_FINALLY<=");
        System.out.println(rErro);
        System.out.println(rOk);

        // 4. Matriz (array de arrays) e iinc em laco
        int[][] grade = new int[2][3];
        int acum = 0;
        for (int i = 0; i < 2; i++) {
            for (int j = 0; j < 3; j++) {
                grade[i][j] = (i + 1) * 10 + (j + 1); // 11,12,13 e 21,22,23
                acum += grade[i][j];
            }
        }
        int somaLoop = 0;
        for (int k = 1; k <= 5; k++) { // exercita iinc
            somaLoop += k * 2; // 2+4+6+8+10 = 30
        }
        System.out.println("=>MATRIZ_LOOP<=");
        System.out.println(grade[1][2]); // 23
        System.out.println(acum);      // 102
        System.out.println(somaLoop);  // 30

        // 5. Fechamento com StringBuilder
        StringBuilder sb = new StringBuilder();
        sb.append("HARDCORE=").append(refN1.operar(5)).append('|').append(rErro).append('|').append(rOk).append('|').append(acum);
        System.out.println("=>FINAL_TA6<=");
        System.out.println(sb.toString());
    }

    static void putStaticTest(int delta) {
        contadorGlobal = contadorGlobal + delta;
    }
}