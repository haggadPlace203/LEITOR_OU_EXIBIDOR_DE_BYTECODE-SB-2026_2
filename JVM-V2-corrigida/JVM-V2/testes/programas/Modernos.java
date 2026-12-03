// min: 8
interface Saudavel { default String saudar() { return "ola de " + quem(); } String quem(); static int dobro(int x) { return x * 2; } }
interface Educado extends Saudavel { default String saudar() { return "bom dia, " + Saudavel.super.saudar(); } }
class Gato implements Saudavel { public String quem() { return "gato"; } }
class Mordomo implements Educado { public String quem() { return "mordomo"; } }
class Caixa<T> { T valor; Caixa(T v) { valor = v; } T pega() { return valor; } }
class Par<A extends Comparable<A>> { A maior(A x, A y) { return x.compareTo(y) >= 0 ? x : y; } }
public class Modernos {
    class Interna { int v = base + 1; }
    int base = 10;
    static int soma(int... xs) { int s = 0; for (int x : xs) s += x; return s; }
    static String dia(String s) { switch (s) { case "seg": return "1"; case "ter": return "2"; case "Aa": return "3"; case "BB": return "4"; default: return "?"; } }
    public static void main(String[] args) {
        System.out.println(new Gato().saudar()); System.out.println(new Mordomo().saudar()); Saudavel s = new Mordomo(); System.out.println(s.saudar()); System.out.println(Saudavel.dobro(21));
        Caixa<String> c = new Caixa<>("generico"); String x = c.pega(); System.out.println(x.length());
        System.out.println(new Par<String>().maior("abc", "abd"));
        System.out.println(soma()); System.out.println(soma(1, 2, 3));
        String[] ds = {"seg", "ter", "Aa", "BB", "qua"}; for (String d : ds) System.out.println(dia(d));
        Modernos m = new Modernos(); Modernos.Interna in = m.new Interna(); System.out.println(in.v);
        final int fora = 5; Saudavel anon = new Saudavel() { public String quem() { return "anonimo " + fora; } }; System.out.println(anon.saudar());
        class Local { int quadrado() { return fora * fora; } } System.out.println(new Local().quadrado());
        assert false : "nunca";
        try (Recurso r1 = new Recurso("a"); Recurso r2 = new Recurso("b")) { System.out.println("corpo"); throw new IllegalStateException("no corpo"); }
        catch (IllegalStateException | IllegalArgumentException e) { System.out.println(e.getMessage()); }
        long n = 1_000_000L; System.out.println(n + " " + 0b1010);
    }
}
class Recurso implements AutoCloseable { String n; Recurso(String n) { this.n = n; System.out.println("abre " + n); } public void close() { System.out.println("fecha " + n); } }
