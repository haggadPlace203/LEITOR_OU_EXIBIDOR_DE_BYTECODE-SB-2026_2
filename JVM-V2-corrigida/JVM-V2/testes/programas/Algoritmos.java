public class Algoritmos {
    static int fib(int n) { return n < 2 ? n : fib(n - 1) + fib(n - 2); }
    static long fat(long n) { return n <= 1 ? 1 : n * fat(n - 1); }
    static int mdc(int a, int b) { while (b != 0) { int t = a % b; a = b; b = t; } return a; }
    static void hanoi(int n, char a, char b, char c) { if (n == 0) return; hanoi(n - 1, a, c, b); System.out.println(a + "->" + c); hanoi(n - 1, b, a, c); }
    static double[][] mult(double[][] a, double[][] b) { double[][] r = new double[a.length][b[0].length]; for (int i = 0; i < a.length; i++) for (int j = 0; j < b[0].length; j++) for (int k = 0; k < b.length; k++) r[i][j] += a[i][k] * b[k][j]; return r; }
    static boolean par(int n) { return n == 0 ? true : impar(n - 1); }
    static boolean impar(int n) { return n == 0 ? false : par(n - 1); }
    static long mistura(int a, long b, float c, double d, boolean e, char f, byte g, short h, long i, int j) { return a + b + (long) c + (long) d + (e ? 1 : 0) + f + g + h + i + j; }
    double acumula; double soma(double a, double b) { acumula += a * b; return acumula; }
    public static void main(String[] args) {
        System.out.println(fib(25)); System.out.println(fat(20)); System.out.println(mdc(1071, 462)); hanoi(4, 'A', 'B', 'C');
        double[][] a = {{1, 2}, {3, 4}}; double[][] r = mult(mult(a, a), a); System.out.println(r[0][0] + " " + r[1][1]);
        System.out.println(par(1000) + " " + impar(77)); System.out.println(mistura(1, 2L, 3.9f, 4.9, true, 'A', (byte) -1, (short) -2, 1000000000000L, 9));
        Algoritmos al = new Algoritmos(); al.soma(1.5, 2); System.out.println(al.soma(3, 4));
        long h = 1125899906842597L; for (int i = 0; i < 1000000; i++) h = 31 * h + (i ^ (i >>> 3)); System.out.println(h);
    }
}
