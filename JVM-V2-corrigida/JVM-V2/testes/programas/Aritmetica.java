public class Aritmetica {
    static void i(String r, int v) { System.out.println(r + "=" + v); }
    static void ints(int a, int b) {
        System.out.println("int " + a + " " + b);
        i("add", a + b); i("sub", a - b); i("mul", a * b);
        if (b != 0) { i("div", a / b); i("rem", a % b); }
        i("neg", -a); i("shl", a << b); i("shr", a >> b); i("ushr", a >>> b);
        i("and", a & b); i("or", a | b); i("xor", a ^ b); i("not", ~a);
        i("b", (byte) a); i("c", (char) a); i("s", (short) a);
        System.out.println((long) a); System.out.println((float) a); System.out.println((double) a);
        System.out.println((a == b) + " " + (a != b) + " " + (a < b) + " " + (a <= b) + " " + (a > b) + " " + (a >= b));
    }
    static void longs(long a, long b, int n) {
        System.out.println("long " + a + " " + b);
        System.out.println(a + b); System.out.println(a - b); System.out.println(a * b);
        if (b != 0) { System.out.println(a / b); System.out.println(a % b); }
        System.out.println(-a); System.out.println(a << n); System.out.println(a >> n); System.out.println(a >>> n);
        System.out.println(a & b); System.out.println(a | b); System.out.println(a ^ b);
        System.out.println((int) a); System.out.println((float) a); System.out.println((double) a);
        System.out.println((a == b) + " " + (a < b) + " " + (a > b));
    }
    static void floats(float a, float b) {
        System.out.println("float " + a + " " + b);
        System.out.println(a + b); System.out.println(a - b); System.out.println(a * b);
        System.out.println(a / b); System.out.println(a % b); System.out.println(-a);
        System.out.println((int) a); System.out.println((long) a); System.out.println((double) a);
        System.out.println((a == b) + " " + (a != b) + " " + (a < b) + " " + (a <= b) + " " + (a > b) + " " + (a >= b));
    }
    static void doubles(double a, double b) {
        System.out.println("double " + a + " " + b);
        System.out.println(a + b); System.out.println(a - b); System.out.println(a * b);
        System.out.println(a / b); System.out.println(a % b); System.out.println(-a);
        System.out.println((int) a); System.out.println((long) a); System.out.println((float) a);
        System.out.println((a == b) + " " + (a != b) + " " + (a < b) + " " + (a <= b) + " " + (a > b) + " " + (a >= b));
    }
    public static void main(String[] args) {
        int[] vi = {0, 1, -1, 2, 5, -7, 31, 33, 127, 128, -129, 32767, 32768, 65535, 65536, Integer.MAX_VALUE, Integer.MIN_VALUE};
        for (int x = 0; x < vi.length; x++) for (int y = 0; y < vi.length; y += 2) ints(vi[x], vi[y]);
        ints(Integer.MIN_VALUE, -1);
        long[] vl = {0L, 1L, -1L, 7L, -13L, 4294967296L, 123456789012345L, Long.MAX_VALUE, Long.MIN_VALUE};
        for (int x = 0; x < vl.length; x++) for (int y = 0; y < vl.length; y++) longs(vl[x], vl[y], y * 13 + x);
        float[] vf = {0f, -0.0f, 1f, -1.5f, 3.14159f, 1e-10f, 1e7f, 1.0E-3f, 123456.78f, 3.4e38f, 1.4e-45f, 3e9f, -1e20f,
                      Float.NaN, Float.POSITIVE_INFINITY, Float.NEGATIVE_INFINITY, 100.0f, 0.1f, 33.333332f};
        for (int x = 0; x < vf.length; x++) for (int y = 0; y < vf.length; y++) floats(vf[x], vf[y]);
        double[] vd = {0d, -0.0d, 1d, -2.5d, 0.1d, 0.2d, 1e-4d, 1e7d, 9999999d, 1e21d, 1.0e300d, 4.9e-324d, 1e19d, -3e10d,
                      Double.NaN, Double.POSITIVE_INFINITY, Double.NEGATIVE_INFINITY, 100d, 1.0d / 3.0d, 2.0d / 3.0d};
        for (int x = 0; x < vd.length; x++) for (int y = 0; y < vd.length; y++) doubles(vd[x], vd[y]);
        double acc = 0; float fa = 0; for (int k = 1; k < 400; k++) { acc += 1.0 / k; fa += 1.0f / k; System.out.println(acc); System.out.println(fa); System.out.println(k * 0.1); System.out.println(k * 0.7f); }
        int c = 10; c += 1000; c -= 5000; c++; c--; i("iinc", c);
        for (int k = 0; k < 100000; k += 30000) i("k", k);
        for (int k = 0; k > -100000; k -= 129) c ^= k; i("c", c);
        byte bt = 120; bt += 20; i("byte", bt); short sh = 32000; sh += 1000; i("short", sh); char ch = 65535; ch++; i("char", ch);
        long L = 5; L += 3.7; System.out.println(L);
    }
}
