interface Forma { int CONSTANTE = 7; double area(); String nome(); }
interface Escalavel extends Forma { void escalar(double f); }
abstract class Base implements Forma {
    protected String id = "base"; static int criadas; int ordem;
    Base() { ordem = ++criadas; System.out.println("Base() " + ordem + " " + descricao()); }
    public String descricao() { return "Base"; }
    public String toString() { return nome() + " area=" + area(); }
}
class Circulo extends Base implements Escalavel {
    double r; String id = "circulo";
    Circulo(double r) { super(); this.r = r; }
    public double area() { return 3.14159 * r * r; }
    public String nome() { return "Circulo"; }
    public void escalar(double f) { r *= f; }
    public String descricao() { return "Circulo r=" + r; }
    String ids() { return id + "/" + super.id + "/" + ((Base) this).id; }
}
class Retangulo extends Base {
    int l, a; Retangulo(int l, int a) { this.l = l; this.a = a; }
    Retangulo(int lado) { this(lado, lado); }
    public double area() { return l * a; }
    public String nome() { return "Retangulo"; }
}
class Quadrado extends Retangulo {
    Quadrado(int l) { super(l); }
    public String nome() { return "Quadrado de " + super.nome(); }
    public String toString() { return "[" + super.toString() + "]"; }
}
class No { int v; No esq, dir; No(int v) { this.v = v; }
    static No inserir(No r, int v) { if (r == null) return new No(v); if (v < r.v) r.esq = inserir(r.esq, v); else r.dir = inserir(r.dir, v); return r; }
    static void emOrdem(No r) { if (r == null) return; emOrdem(r.esq); System.out.print(r.v + ","); emOrdem(r.dir); }
}
class Tipos { boolean z; byte b; char c; short s; int i; long j; float f; double d; String t;
    static boolean Z; static byte B; static char C; static short S; static int I; static long J; static float F; static double D; static Object O; }
class SubTipos extends Tipos { long extra; int i; }
class P { private int segredo() { return 1; } int chama() { return segredo(); } static String quem() { return "P"; } String ola() { return "P.ola"; } }
class Q extends P { int segredo() { return 2; } static String quem() { return "Q"; } String ola() { return "Q.ola>" + super.ola(); } }
class R extends Q { String ola() { return "R.ola>" + super.ola(); } }
class Chave { int k; Chave(int k) { this.k = k; } public boolean equals(Object o) { return o instanceof Chave && ((Chave) o).k == k; } public int hashCode() { return k * 31; } }
public class Objetos {
    int contador; static Objetos unico = new Objetos();
    void incrementa(int n) { contador += n; }
    synchronized void sinc() { contador++; }
    public static void main(String[] args) {
        Forma[] fs = {new Circulo(1.5), new Retangulo(2, 3), new Quadrado(4)};
        double total = 0;
        for (int i = 0; i < fs.length; i++) { System.out.println(fs[i]); System.out.println(fs[i].nome()); total += fs[i].area(); }
        System.out.println(total); System.out.println(Base.criadas + " " + Forma.CONSTANTE);
        Circulo c = (Circulo) fs[0]; c.escalar(2); System.out.println(c.area() + " " + c.ids());
        Escalavel e = c; e.escalar(0.5); System.out.println(e.area()); System.out.println(String.valueOf(e));
        System.out.println((fs[1] instanceof Escalavel) + " " + (fs[0] instanceof Escalavel) + " " + (fs[2] instanceof Retangulo) + " " + (fs[1] instanceof Quadrado) + " " + (null instanceof Base));
        try { Circulo x = (Circulo) fs[1]; System.out.println(x); } catch (ClassCastException ex) { System.out.println(ex.getMessage()); }
        No raiz = null; for (int i = 0; i < 40; i++) raiz = No.inserir(raiz, (i * 37) % 41); No.emOrdem(raiz); System.out.println();
        SubTipos st = new SubTipos(); st.z = true; st.b = -3; st.c = 'k'; st.s = -300; st.i = 5; st.j = -6L; st.f = 1.5f; st.d = 2.25; st.t = "t"; st.extra = 77L; ((Tipos) st).i = 9;
        System.out.println("" + st.z + st.b + st.c + st.s + st.i + st.j + st.f + st.d + st.t + st.extra + ((Tipos) st).i);
        Tipos.Z = true; Tipos.B = 100; Tipos.C = 'w'; Tipos.S = 1000; Tipos.I = -1; Tipos.J = Long.MIN_VALUE; Tipos.F = -0.5f; Tipos.D = 6.5; SubTipos.O = "obj";
        System.out.println("" + Tipos.Z + Tipos.B + Tipos.C + Tipos.S + SubTipos.I + Tipos.J + Tipos.F + Tipos.D + Tipos.O);
        P p = new R(); System.out.println(p.chama() + " " + p.ola() + " " + P.quem() + " " + Q.quem()); System.out.println(((Q) p).segredo());
        unico.incrementa(5); unico.sinc(); synchronized (unico) { unico.contador *= 2; } System.out.println(unico.contador);
        Chave k1 = new Chave(3), k2 = new Chave(3); System.out.println(k1.equals(k2) + " " + (k1 == k2) + " " + k1.hashCode());
        Object o1 = new Object(); System.out.println(o1.equals(o1) + " " + o1.equals(k1) + " " + (o1.hashCode() == o1.hashCode()));
        System.out.println(k1.getClass().getName() + " " + (k1.getClass() == k2.getClass()) + " " + c.getClass().getSimpleName());
        Objetos nulo = null;
        try { nulo.incrementa(1); } catch (NullPointerException ex) { System.out.println("NPE invoke"); }
        try { nulo.contador = 1; } catch (NullPointerException ex) { System.out.println("NPE putfield"); }
        try { System.out.println(nulo.contador); } catch (NullPointerException ex) { System.out.println("NPE getfield"); }
        try { synchronized (nulo) { } } catch (NullPointerException ex) { System.out.println("NPE monitor"); }
        for (int i = 0; i < 100000; i++) new No(i);
        System.out.println("fim");
    }
}
