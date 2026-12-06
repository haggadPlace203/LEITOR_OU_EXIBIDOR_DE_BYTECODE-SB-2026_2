// 1. A SUPERCLASSE (PAI)
class Veiculo {
    String marca;

    static {
        System.out.println("[Static] 1. Molde base VEICULO carregado.");
    }

    {
        System.out.println("[Instancia] A. Chassi generico estruturado.");
    }

    public Veiculo(String marca) {
        this.marca = marca;
        System.out.println("[Construtor] B. Marca registrada no Pai: " + marca);
    }
}

// 2. AS SUBCLASSES (FILHOS)
class Carro extends Veiculo {
    static {
        System.out.println("[Static] 2. Molde CARRO carregado.");
    }

    {
        System.out.println("[Instancia] C. Carroceria e 4 rodas acopladas.");
    }

    public Carro(String marca) {
        super(marca);
        System.out.println("[Construtor] D. CARRO finalizado com sucesso!");
    }
}

class Moto extends Veiculo {
    static {
        System.out.println("[Static] 3. Molde MOTO carregado.");
    }

    {
        System.out.println("[Instancia] E. Guidao e 2 rodas acoplados.");
    }

    public Moto(String marca) {
        super(marca);
        System.out.println("[Construtor] F. MOTO finalizada com sucesso!");
    }
}

class Caminhao extends Veiculo {
    static {
        System.out.println("[Static] 4. Molde CAMINHÃO carregado.");
    }

    {
        System.out.println("[Instancia] G. Cabine e eixos pesados acoplados.");
    }

    public Caminhao(String marca) {
        super(marca);
        System.out.println("[Construtor] H. CAMINHAO finalizado com sucesso!");
    }
}

// 3. O PONTO DE PARTIDA (A GARAGEM)
public class Garagem {
    public static void main(String[] args) {
        System.out.println("=== A GARAGEM FOI ABERTA (MAIN) ===\n");

        System.out.println("--- Fabricando o Carro ---");
        Carro car = new Carro("Ferrari");

        System.out.println("\n--- Fabricando a Moto ---");
        Moto mot = new Moto("Honda");

        System.out.println("\n--- Fabricando o Caminhão ---");
        Caminhao cam = new Caminhao("Volvo");

        System.out.println("\n=== FIM DO PROGRAMA ===");
    }
}
