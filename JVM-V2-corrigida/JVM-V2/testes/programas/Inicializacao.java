class A { static { System.out.println("clinit A"); } static int x = 10; static final int CONST = 5; static final String S = "const"; static void toca() {} }
class B extends A { static { System.out.println("clinit B"); } static int y = x * 2; { System.out.println("bloco B"); } B() { super(); System.out.println("init B"); } }
class C { static { System.out.println("clinit C"); } static int z = D.w + 1; }
class D { static int w = C.z + 1; static { System.out.println("clinit D w=" + w); } }
interface I { int V = Inicializacao.marca("I"); }
class E { static E eu = new E(); static int n = 5; int copia; E() { copia = n; } }
class F { static long grande = calcula(); static long calcula() { long r = 1; for (int i = 1; i <= 20; i++) r *= i; return r; } }
public class Inicializacao {
    static { System.out.println("clinit principal"); }
    static int marca(String s) { System.out.println("marca " + s); return 3; }
    public static void main(String[] args) {
        System.out.println("main");
        System.out.println(A.CONST + A.S);
        System.out.println(B.x);
        System.out.println("---");
        System.out.println(B.y);
        new B(); new B();
        System.out.println(C.z + " " + D.w);
        System.out.println(I.V);
        System.out.println(E.eu.copia + " " + E.n);
        System.out.println(F.grande);
    }
}
