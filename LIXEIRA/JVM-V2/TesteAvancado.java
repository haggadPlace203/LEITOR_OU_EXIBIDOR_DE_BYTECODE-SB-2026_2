class Pai {
    public int calcular(int x) {
        return x * 2;
    }
}

class Filho extends Pai {
    @Override
    public int calcular(int x) {
        return x * 3; // Sobrescrita (testa despacho dinâmico no invokevirtual)
    }
}

public class TesteAvancado {
    public static void main(String[] args) {
        // 1. Tipos de 64 bits (Categoria 2 - ocupam 2 slots na pilha e locals)
        // Testa: lconst, lstore, lload, ladd, dconst, dstore, dload, dadd, d2i, l2i
        long grande1 = 100000L;
        long grande2 = 250000L;
        long somaLong = grande1 + grande2; // 350000

        double d1 = 10.5;
        double d2 = 4.5;
        double somaDouble = d1 + d2;       // 15.0

        // 2. Polimorfismo e Herança
        // Testa: resolução de métodos na superclasse e despacho dinâmico
        Pai objPolimorfico = new Filho();
        int resPoli = objPolimorfico.calcular(10); // Esperado: 30 (chama Filho, não Pai)

        // 3. Array Multidimensional (Matriz)
        // Testa: multianewarray, aaload, iastore, iaload
        int[][] matriz = new int[2][2];
        matriz[0][0] = 5;
        matriz[1][1] = 15;
        int somaMatriz = matriz[0][0] + matriz[1][1]; // 20

        // 4. Switch (tableswitch / lookupswitch)
        int opcao = 2;
        int resSwitch = 0;
        switch (opcao) {
            case 1: resSwitch = 100; break;
            case 2: resSwitch = 200; break;
            case 3: resSwitch = 300; break;
            default: resSwitch = -1;
        }

        System.out.println((int) somaLong);   // Esperado: 350000
        System.out.println((int) somaDouble); // Esperado: 15
        System.out.println(resPoli);          // Esperado: 30
        System.out.println(somaMatriz);       // Esperado: 20
        System.out.println(resSwitch);        // Esperado: 200
    }
}
