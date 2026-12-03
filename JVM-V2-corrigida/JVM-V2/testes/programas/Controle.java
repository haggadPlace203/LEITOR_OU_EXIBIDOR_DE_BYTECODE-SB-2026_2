public class Controle {
    static int denso(int x) { switch (x) { case 0: return 10; case 1: return 11; case 2: return 12; case 3: return 13; case 5: return 15; default: return -1; } }
    static int esparso(int x) { switch (x) { case -1000000: return 1; case -1: return 2; case 0: return 3; case 77: return 4; case 100000: return 5; case Integer.MAX_VALUE: return 6; default: return 0; } }
    static char letra(char c) { switch (c) { case 'a': case 'b': return 'x'; case 'z': return 'y'; default: return c; } }
    static int muitas() {
        int a0=0,a1=1,a2=2,a3=3,a4=4,a5=5,a6=6,a7=7,a8=8,a9=9;
        return a0+a1+a2+a3+a4+a5+a6+a7+a8+a9;
    }
    static boolean nulo(Object o) { return o == null; }
    static boolean naoNulo(Object o) { return o != null; }
    public static void main(String[] args) {
        for (int i = -3; i < 9; i++) System.out.println(denso(i));
        int[] v = {-1000000, -999999, -1, 0, 1, 77, 100000, Integer.MAX_VALUE, Integer.MIN_VALUE};
        for (int i = 0; i < v.length; i++) System.out.println(esparso(v[i]));
        System.out.println(letra('a')); System.out.println(letra('b')); System.out.println(letra('z')); System.out.println(letra('q'));
        System.out.println(muitas());
        Object o = new Object(), p = new Object();
        System.out.println(nulo(o) + " " + nulo(null) + " " + naoNulo(o) + " " + naoNulo(null));
        System.out.println((o == p) + " " + (o != p) + " " + (o == o));
        if (o != p) System.out.println("diferentes"); if (o == o) System.out.println("iguais");
        int n = 0; do { n++; } while (n < 50); System.out.println(n);
        fora: for (int i = 0; i < 20; i++) { for (int j = 0; j < 20; j++) { if (j == 5) continue fora; if (i == 7) break fora; n += j; } }
        System.out.println(n);
        boolean b = n > 3 && n < 1000 || n == -1; System.out.println(b ? "sim" : "nao");
        System.out.println(!b);
        long soma = 0; for (long i = 0; i < 2000000L; i++) soma += i; System.out.println(soma);
    }
}
