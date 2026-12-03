// min: 8
public class Recursos {
    interface Forma extends Comparable<Forma> { double area(); String nome(); }
    static abstract class Base implements Forma {
        static int criadas;
        final int id;
        { criadas++; }
        Base() { id = criadas; }
        public int compareTo(Forma o) { return Double.compare(area(), o.area()); }
        public String toString() { return nome() + "#" + id + "(" + area() + ")"; }
    }
    static class Quadrado extends Base { double l; Quadrado(double l) { this.l = l; } public double area() { return l * l; } public String nome() { return "Quadrado"; } }
    static class Circulo extends Base { double r; Circulo(double r) { this.r = r; } public double area() { return Math.PI * r * r; } public String nome() { return "Circulo"; } }
    class Interna { int dobro() { return valor * 2; } }
    int valor = 21;
    static class Caixa<T> { T item; Caixa(T i) { item = i; } T get() { return item; } }
    static class No { int v; No prox; No(int v, No p) { this.v = v; prox = p; } }
    static class MinhaExcecao extends Exception { int codigo; MinhaExcecao(String m, int c) { super(m); codigo = c; } }

    static int soma(int... xs) { int s = 0; for (int x : xs) s += x; return s; }
    static int fundo(int n) { return fundo(n + 1) + 1; }
    static void falha(int c) throws MinhaExcecao { throw new MinhaExcecao("codigo " + c, c); }
    static int comFinally() { int x = 1; try { return x; } finally { x = 2; System.out.println("finally " + x); } }

    public static void main(String[] args) {
        Forma[] f = { new Quadrado(3), new Circulo(1), new Quadrado(1.5), new Circulo(2) };
        for (int i = 1; i < f.length; i++) {
            Forma k = f[i]; int j = i - 1;
            while (j >= 0 && f[j].compareTo(k) > 0) { f[j + 1] = f[j]; j--; }
            f[j + 1] = k;
        }
        for (Forma x : f) System.out.println(x);
        System.out.println(Base.criadas);
        Recursos r = new Recursos();
        System.out.println(r.new Interna().dobro());
        Caixa<String> c = new Caixa<>("texto");
        System.out.println(c.get().length());
        No lista = null;
        for (int i = 0; i < 100000; i++) lista = new No(i, lista);
        long s = 0; for (No n = lista; n != null; n = n.prox) s += n.v;
        System.out.println(s);
        System.out.println(soma() + " " + soma(1, 2, 3));
        String cmd = "dois";
        switch (cmd) { case "um": System.out.println(1); break; case "dois": System.out.println(2); break; default: System.out.println(0); }
        externo: for (int i = 0; ; i++) for (int j = 0; j < 10; j++) if (i * j > 20) { System.out.println(i + "," + j); break externo; }
        try { fundo(0); } catch (StackOverflowError e) { System.out.println("estouro capturado"); }
        try { falha(42); } catch (MinhaExcecao e) { System.out.println(e.getMessage() + " " + e.codigo); System.out.println(e); }
        System.out.println(comFinally());
        Comparable<Forma> an = new Quadrado(2) { public String nome() { return "Anonimo"; } };
        System.out.println(an);
        String t = "  Ola, Mundo!  ".trim();
        System.out.println(t.toUpperCase() + "|" + t.toLowerCase() + "|" + t.indexOf('o') + "|" + t.lastIndexOf("o") + "|" + t.substring(5) + "|" + t.charAt(0));
        System.out.println(t.replace('o', '0') + " " + t.startsWith("Ola") + " " + t.endsWith("!") + " " + t.contains("Mun") + " " + t.isEmpty() + " " + t.hashCode());
        System.out.println(t.compareTo("Ola") + " " + t.equals("Ola, Mundo!") + " " + t.equalsIgnoreCase("OLA, MUNDO!") + " " + "a".concat("b") + String.valueOf(3.5) + new String(t.toCharArray(), 0, 3));
        StringBuilder sb = new StringBuilder();
        sb.append('a').append(1).append(2L).append(1.5f).append(true).append((Object) null).append(new char[]{'x','y'});
        sb.insert(0, "[").append(']'); sb.setCharAt(1, 'A'); sb.deleteCharAt(2);
        System.out.println(sb + " " + sb.length() + " " + sb.reverse());
        Object o = "s"; System.out.println((o instanceof String) + " " + (o instanceof Forma));
        char ch = 'A'; ch += 2; byte b = (byte) 200; short sh = (short) 70000;
        System.out.println(ch + " " + b + " " + sh + " " + Long.MAX_VALUE + " " + Integer.MIN_VALUE);
        synchronized (r) { assert r.valor > 100 : "desligado por padrao"; }
        System.out.println(Math.max(3, 9) + " " + Math.min(-1L, 1L) + " " + Math.abs(-2.5) + " " + Math.sqrt(2) + " " + Math.pow(2, 10) + " " + Math.floor(-1.5) + " " + Math.ceil(-1.5) + " " + Math.round(-2.5));
        int[][] m = new int[3][]; try { m[1][0] = 1; } catch (NullPointerException e) { System.out.println("NPE"); }
        try { Object[] os = new String[1]; os[0] = r; } catch (ArrayStoreException e) { System.out.println(e); }
        try { Object q = r; String q2 = (String) q; } catch (ClassCastException e) { System.out.println("CCE"); }
        try { int[] z = new int[-1]; } catch (NegativeArraySizeException e) { System.out.println("NASE " + e.getMessage()); }
        try { "abc".charAt(10); } catch (StringIndexOutOfBoundsException e) { System.out.println("SIOOBE"); }
        try { Integer.parseInt("x1"); } catch (NumberFormatException e) { System.out.println(e.getMessage()); }
        try { throw new UnsupportedOperationException("nao"); } catch (IllegalArgumentException | UnsupportedOperationException e) { System.out.println(e); }
        throw new IllegalStateException("fim", new RuntimeException("causa"));
    }
}
