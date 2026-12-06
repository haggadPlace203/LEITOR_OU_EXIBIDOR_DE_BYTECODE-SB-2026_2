public class T19CustomSemCatch { static class Falha extends RuntimeException{ Falha(){ super("deu ruim"); } } public static void main(String[] a){ System.out.println("a"); throw new Falha(); } }
