package pacote.util;
public class Contador { public static int total; private int n; public void inc() { n++; total++; } public int valor() { return n; } public String toString() { return "Contador(" + n + ")"; } }
