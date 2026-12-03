class MinhaExcecao extends Exception { int codigo; MinhaExcecao(String m, int c) { super(m); codigo = c; } }
class OutraExcecao extends RuntimeException { OutraExcecao() {} OutraExcecao(String m) { super(m); } OutraExcecao(String m, Throwable c) { super(m, c); } }
class ComMensagem extends Exception { public String getMessage() { return "mensagem sobrescrita"; } }
class ComToString extends RuntimeException { public String toString() { return "toString proprio"; } }
class Ruim { static int x; static { x = 1 / zero(); } static int zero() { return 0; } static void f() {} }
public class Excecoes {
    static int fin(int n) { try { if (n == 0) throw new RuntimeException("zero"); return n; } catch (RuntimeException e) { return -1; } finally { System.out.println("finally " + n); } }
    static int finSobrepoe() { try { return 1; } finally { return 2; } }
    static int finValor() { int x = 1; try { return x; } finally { x = 2; } }
    static long finLong() { long x = 10L; try { return x; } finally { x = 20L; System.out.println(x); } }
    static void lanca(int n) throws MinhaExcecao { if (n == 0) throw new MinhaExcecao("fundo", 42); lanca(n - 1); }
    static int recursao(int n) { return recursao(n + 1) + 1; }
    static void aninhado(int modo) {
        try {
            try { if (modo == 1) throw new IllegalArgumentException("a"); if (modo == 2) throw new IllegalStateException("b"); if (modo == 3) throw new Error("c"); System.out.println("ok " + modo); }
            catch (IllegalArgumentException e) { System.out.println("interno " + e.getMessage()); throw new OutraExcecao("relancada", e); }
            finally { System.out.println("fin interno"); }
        } catch (OutraExcecao e) { System.out.println(e.getMessage() + " <- " + e.getCause().getMessage()); System.out.println(e); System.out.println(e.getCause()); }
        catch (RuntimeException e) { System.out.println("externo " + e); }
        catch (Throwable t) { System.out.println("throwable " + t); }
        finally { System.out.println("fin externo"); }
    }
    public static void main(String[] args) {
        System.out.println(fin(1)); System.out.println(fin(0)); System.out.println(finSobrepoe()); System.out.println(finValor()); System.out.println(finLong());
        for (int i = 0; i < 4; i++) aninhado(i);
        try { lanca(5); } catch (MinhaExcecao e) { System.out.println(e.getMessage() + " " + e.codigo); System.out.println(e); }
        try { System.out.println(1 / 0); } catch (ArithmeticException e) { System.out.println(e.getMessage()); System.out.println(e); }
        try { System.out.println(1L / 0L); } catch (ArithmeticException e) { System.out.println(e); }
        try { System.out.println(1 % 0); } catch (ArithmeticException e) { System.out.println(e); }
        try { System.out.println(1L % 0L); } catch (Exception e) { System.out.println(e); }
        System.out.println(1.0 / 0); System.out.println(0.0 % 0);
        try { String s = null; s.length(); } catch (NullPointerException e) { System.out.println(e.getClass().getName()); }
        try { Object o = "x"; Excecoes e = (Excecoes) o; System.out.println(e); } catch (ClassCastException e) { System.out.println(e); }
        try { throw null; } catch (NullPointerException e) { System.out.println("throw null"); }
        try { recursao(0); } catch (StackOverflowError e) { System.out.println("pilha estourou"); }
        try { throw new ComMensagem(); } catch (Exception e) { System.out.println(e.getMessage()); System.out.println(e.getLocalizedMessage()); System.out.println(e); System.out.println("x " + e); }
        try { throw new ComToString(); } catch (Exception e) { System.out.println(e); }
        try { throw new OutraExcecao(); } catch (Exception e) { System.out.println(e.getMessage()); System.out.println(e); }
        RuntimeException w = new RuntimeException(new MinhaExcecao("interna", 1)); System.out.println(w.getMessage()); System.out.println(w);
        Throwable ic = new Exception("x"); ic.initCause(w); System.out.println(ic.getCause() == w);
        try { Ruim.f(); } catch (ExceptionInInitializerError e) { System.out.println("EIIE " + e.getCause()); }
        try { Ruim.f(); } catch (NoClassDefFoundError e) { System.out.println("NCDFE"); }
        try { Integer.parseInt("12a"); } catch (NumberFormatException e) { System.out.println(e.getMessage()); }
        try { "abc".charAt(10); } catch (StringIndexOutOfBoundsException e) { System.out.println(e.getMessage()); }
        try { "abc".substring(5); } catch (StringIndexOutOfBoundsException e) { System.out.println(e.getMessage()); }
        try { "abc".substring(2, 1); } catch (StringIndexOutOfBoundsException e) { System.out.println(e.getMessage()); }
        int cont = 0; for (int i = 0; i < 20000; i++) { try { if (i % 2 == 0) throw new OutraExcecao(); cont++; } catch (OutraExcecao e) { cont += 2; } } System.out.println(cont);
        try { try { throw new Exception("primeira"); } finally { System.out.println("limpa"); } } catch (Exception e) { System.out.println(e.getMessage()); }
        System.out.println("fim");
    }
}
