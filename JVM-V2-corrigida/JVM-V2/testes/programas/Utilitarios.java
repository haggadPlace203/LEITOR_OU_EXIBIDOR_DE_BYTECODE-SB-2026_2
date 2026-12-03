public class Utilitarios {
    static void c(char x) {
        System.out.println("" + x + Character.isDigit(x) + Character.isLetter(x) + Character.isLetterOrDigit(x) + Character.isUpperCase(x)
            + Character.isLowerCase(x) + Character.isWhitespace(x) + Character.toUpperCase(x) + Character.toLowerCase(x));
    }
    public static void main(String[] args) {
        int[] i = { 0, 1, -1, 255, Integer.MAX_VALUE, Integer.MIN_VALUE };
        for (int k = 0; k < i.length; k++) {
            int x = i[k];
            System.out.println(Integer.toBinaryString(x) + " " + Integer.toOctalString(x) + " " + Integer.toHexString(x) + " " + Integer.toString(x));
            System.out.println(Long.toBinaryString(x) + " " + Long.toOctalString(x) + " " + Long.toHexString(x) + " " + Long.toString(x));
        }
        double[] d = { 0.0, -0.0, 1.5, -1.5, 0.0 / 0.0, -(0.0 / 0.0), 1.0 / 0.0, -1.0 / 0.0 };
        for (int a = 0; a < d.length; a++) {
            for (int b = 0; b < d.length; b++) System.out.print("" + Double.compare(d[a], d[b]) + Float.compare((float) d[a], (float) d[b]) + ";");
            System.out.println(" " + Double.isNaN(d[a]) + Double.isInfinite(d[a]) + Float.isNaN((float) d[a]) + Float.isInfinite((float) d[a])
                + " " + Double.doubleToLongBits(d[a]) + " " + Float.floatToIntBits((float) d[a]) + " " + Double.longBitsToDouble(Double.doubleToLongBits(d[a]))
                + " " + Float.intBitsToFloat(Float.floatToIntBits((float) d[a])));
        }
        String s = "aZ09 \t\n_@[`{";
        for (int k = 0; k < s.length(); k++) c(s.charAt(k));
        c('é'); c('É'); c('×');
    }
}
