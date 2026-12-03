// codigo: 1
class Falha extends RuntimeException { Falha(String m) { super(m); } }
public class NaoCapturada {
    static void f(int n) { if (n == 0) throw new Falha("deu ruim"); f(n - 1); }
    public static void main(String[] args) { System.out.println("antes"); f(3); System.out.println("depois"); }
}
