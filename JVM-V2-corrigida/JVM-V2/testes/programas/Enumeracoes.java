// min: 6
enum Cor { VERMELHO, VERDE, AZUL }
enum Planeta { MERCURIO(3.3e23), VENUS(4.87e24); final double massa; Planeta(double m) { massa = m; } double dobro() { return massa * 2; } }
enum Op { SOMA { int aplica(int a, int b) { return a + b; } }, VEZES { int aplica(int a, int b) { return a * b; } }; abstract int aplica(int a, int b); }
public class Enumeracoes {
    static String nome(Cor c) { switch (c) { case VERMELHO: return "r"; case VERDE: return "g"; default: return "b"; } }
    public static void main(String[] args) {
        for (Cor c : Cor.values()) System.out.println(c + " " + c.name() + " " + c.ordinal() + " " + nome(c));
        Cor v = Cor.valueOf("AZUL"); System.out.println(v == Cor.AZUL); System.out.println(v.compareTo(Cor.VERMELHO)); System.out.println(v.equals(Cor.VERDE));
        try { Cor.valueOf("ROSA"); } catch (IllegalArgumentException e) { System.out.println(e.getMessage()); }
        for (Planeta p : Planeta.values()) System.out.println(p + " " + p.massa + " " + p.dobro());
        for (Op o : Op.values()) System.out.println(o + " " + o.aplica(6, 7));
        StringBuilder sb = new StringBuilder(); for (int x : new int[]{1, 2, 3}) sb.append(x); System.out.println(sb);
    }
}
