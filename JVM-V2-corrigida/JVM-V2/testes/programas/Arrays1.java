public class Arrays1 {
    public static void main(String[] args) {
        boolean[] z = new boolean[3]; byte[] b = new byte[3]; char[] c = new char[3]; short[] s = new short[3];
        int[] i = new int[3]; long[] l = new long[3]; float[] f = new float[3]; double[] d = new double[3];
        String[] t = new String[3]; Object[] o = new Object[3];
        System.out.println(z[0] + " " + b[0] + " " + (int) c[0] + " " + s[0] + " " + i[0] + " " + l[0] + " " + f[0] + " " + d[0] + " " + t[0] + " " + o[0]);
        z[1] = true; b[1] = (byte) 200; c[1] = 'é'; s[1] = (short) 70000; i[1] = -5; l[1] = 1L << 40; f[1] = 2.5f; d[1] = -1.25; t[1] = "oi"; o[1] = t;
        System.out.println(z[1] + " " + b[1] + " " + c[1] + " " + s[1] + " " + i[1] + " " + l[1] + " " + f[1] + " " + d[1] + " " + t[1]);
        System.out.println(z.length + b.length + c.length + s.length + i.length + l.length + f.length + d.length);
        int[][] m = new int[4][5]; for (int x = 0; x < 4; x++) for (int y = 0; y < 5; y++) m[x][y] = x * y;
        System.out.println(m[3][4] + " " + m.length + " " + m[0].length);
        long[][][] q = new long[2][3][4]; q[1][2][3] = 99; System.out.println(q[1][2][3] + q[0][0][0]);
        double[][] parcial = new double[3][]; System.out.println(parcial[0]); parcial[0] = new double[2]; parcial[0][1] = 7; System.out.println(parcial[0][1]);
        int[][] jag = { {1}, {2, 3}, {4, 5, 6} }; int tot = 0; for (int x = 0; x < jag.length; x++) for (int y = 0; y < jag[x].length; y++) tot += jag[x][y]; System.out.println(tot);
        char[] ch = {'J', 'a', 'v', 'a'}; System.out.println(ch); System.out.println(new String(ch)); System.out.println(new String(ch, 1, 2)); System.out.println(String.valueOf(ch));
        int[] orig = {1, 2, 3, 4, 5}; int[] copia = (int[]) orig.clone(); copia[0] = 100; System.out.println(orig[0] + " " + copia[0]);
        System.arraycopy(orig, 0, orig, 1, 4); for (int x = 0; x < 5; x++) System.out.print(orig[x] + " "); System.out.println();
        Object ob = m; System.out.println((ob instanceof int[][]) + " " + (ob instanceof Object[]) + " " + (ob instanceof int[]));
        ob = t; System.out.println((ob instanceof Object[]) + " " + (ob instanceof String[]) + " " + (ob instanceof Integer[]));
        try { System.out.println(i[3]); } catch (ArrayIndexOutOfBoundsException e) { System.out.println("AIOOBE " + e.getMessage()); }
        try { i[-1] = 0; } catch (IndexOutOfBoundsException e) { System.out.println(e); }
        try { int[] n = new int[-4]; System.out.println(n.length); } catch (NegativeArraySizeException e) { System.out.println("NASE"); }
        try { int[][] n = new int[2][-1]; System.out.println(n.length); } catch (NegativeArraySizeException e) { System.out.println("NASE2"); }
        try { Object[] os = new String[1]; os[0] = new Object(); } catch (ArrayStoreException e) { System.out.println(e); }
        try { int[] nada = null; nada[0] = 1; } catch (NullPointerException e) { System.out.println("NPE"); }
        try { int[] nada = null; System.out.println(nada.length); } catch (NullPointerException e) { System.out.println("NPE len"); }
        try { System.arraycopy(orig, 0, new long[5], 0, 1); } catch (ArrayStoreException e) { System.out.println("ASE copy"); }
        try { System.arraycopy(orig, 3, copia, 0, 4); } catch (ArrayIndexOutOfBoundsException e) { System.out.println("AIOOBE copy"); }
        try { long[] big = new long[Integer.MAX_VALUE]; System.out.println(big.length); } catch (OutOfMemoryError e) { System.out.println("OOM"); }
        int[] primos = new int[1000]; int np = 0; boolean[] comp = new boolean[8000];
        for (int x = 2; x < 8000 && np < 1000; x++) if (!comp[x]) { primos[np++] = x; for (int y = x * x; y < 8000 && y > 0; y += x) comp[y] = true; }
        System.out.println(primos[999]);
        int[] a = new int[200]; for (int x = 0; x < a.length; x++) a[x] = (x * 7919) % 1009;
        ordenar(a, 0, a.length - 1); for (int x = 0; x < a.length; x += 17) System.out.println(a[x]);
        int idx = 0; int[] g = new int[5]; g[idx++] += 5; g[++idx] = g[0]++ + 1; System.out.println(g[0] + " " + g[2] + " " + idx);
        long[] lg = new long[2]; long r = lg[1] = 42L; System.out.println(r + lg[0]++ + ++lg[0]);
    }
    static void ordenar(int[] a, int ini, int fim) {
        if (ini >= fim) return; int p = a[(ini + fim) / 2], i = ini, j = fim;
        while (i <= j) { while (a[i] < p) i++; while (a[j] > p) j--; if (i <= j) { int t = a[i]; a[i] = a[j]; a[j] = t; i++; j--; } }
        ordenar(a, ini, j); ordenar(a, i, fim);
    }
}
