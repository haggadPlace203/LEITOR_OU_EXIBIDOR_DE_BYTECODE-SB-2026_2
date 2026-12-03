public class Textos {
    static void p(Object o) { System.out.println(o); }
    public static void main(String[] args) {
        String s = "Hello, Mundo"; System.out.println(s.length()); System.out.println(s.charAt(4)); p(s.substring(7)); p(s.substring(0, 5));
        System.out.println(s.indexOf('o')); System.out.println(s.indexOf('o', 5)); System.out.println(s.lastIndexOf('o')); System.out.println(s.indexOf("Mun")); System.out.println(s.indexOf("zz")); System.out.println(s.lastIndexOf("l"));
        System.out.println(s.contains("llo")); System.out.println(s.startsWith("Hel")); System.out.println(s.endsWith("do")); System.out.println(s.isEmpty()); System.out.println("".isEmpty());
        p(s.toUpperCase()); p(s.toLowerCase()); p("  apara \t ".trim() + "|"); p(s.replace('l', 'L')); p(s.replace("o", "00")); p("abc".replace("", "-")); p(s.concat("!"));
        System.out.println("abc".compareTo("abd")); System.out.println("abc".compareTo("ab")); System.out.println("b".compareTo("a")); System.out.println("ABC".equalsIgnoreCase("abc")); System.out.println("a".compareToIgnoreCase("B"));
        System.out.println("abc".equals("abc")); System.out.println("abc".equals(null)); System.out.println(s.hashCode()); System.out.println("".hashCode()); System.out.println("um texto bem grande para estourar".hashCode());
        String a = "lit", b = "lit", c = new String("lit"), d = "li"; d += "t";
        System.out.println((a == b) + " " + (a == c) + " " + (a == d) + " " + (a == c.intern()) + " " + (a == d.intern()) + " " + a.equals(d));
        char[] cs = s.toCharArray(); cs[0] = 'J'; System.out.println(cs); System.out.println(s);
        p("acentuação çãõ É ü € 日本語 \uD83D\uDE00"); System.out.println("ação".length()); System.out.println("ação".toUpperCase()); System.out.println('ç'); System.out.println((int) "\uD83D\uDE00".charAt(0));
        p("tab\there\nnova \"aspas\" \\barra\0nulo");
        StringBuilder sb = new StringBuilder(); sb.append(1).append('c').append(2L).append(1.5f).append(2.5).append(true).append("str").append((Object) null).append((String) null).append(new char[]{'x', 'y'}); p(sb); System.out.println(sb.length());
        sb = new StringBuilder("abcdef"); sb.reverse(); p(sb); sb.insert(0, 42); sb.insert(2, "-"); sb.insert(sb.length(), 'z'); p(sb); sb.deleteCharAt(0); sb.delete(1, 3); p(sb); sb.setCharAt(0, 'Q'); System.out.println(sb.charAt(0)); System.out.println(sb.indexOf("d")); sb.setLength(3); p(sb); p(sb.toString().length() + "");
        p(new StringBuilder(16).append("cap").append(new StringBuilder("sb")));
        StringBuffer bf = new StringBuffer(); bf.append("buffer ").append(10); p(bf); p(bf.reverse());
        p(String.valueOf(10)); p(String.valueOf(10L)); p(String.valueOf(1.0f)); p(String.valueOf(1.0)); p(String.valueOf(false)); p(String.valueOf('v')); p(String.valueOf((Object) null));
        String n = null; p("x" + n); p(n + 1); p("" + 'a' + 'b'); System.out.println('a' + 'b'); p("" + 100000000000L + 1.0e10 + 1.0e-7f);
        System.out.println(Integer.parseInt("-2147483648") + Integer.parseInt("+17")); System.out.println(Long.parseLong("9223372036854775807")); System.out.println(Double.parseDouble("3.5e2")); p(Integer.toString(77)); System.out.println(Integer.MAX_VALUE);
        System.out.print("a"); System.out.print(1); System.out.print(2L); System.out.print(3.0f); System.out.print(4.0); System.out.print(true); System.out.print('z'); System.out.print((Object) "o"); System.out.print((String) null); System.out.println();
        System.out.println((String) null); System.out.println((Object) null); System.out.flush();
        System.out.println(Math.abs(-5) + " " + Math.abs(-5L) + " " + Math.abs(-1.5f) + " " + Math.abs(-2.5) + " " + Math.max(1, 2) + " " + Math.min(1L, -2L) + " " + Math.max(-0.0, 0.0) + " " + Math.min(1.0f, Float.NaN));
        System.out.println(Math.sqrt(2) + " " + Math.pow(2, 10) + " " + Math.floor(-1.5) + " " + Math.ceil(-1.5) + " " + Math.round(-1.5) + " " + Math.round(2.5f) + " " + Math.round(0.49999999999999994) + " " + Math.round(Double.NaN));
        String grande = ""; for (int i = 0; i < 300; i++) grande += i % 10; System.out.println(grande.length() + " " + grande.hashCode());
    }
}
