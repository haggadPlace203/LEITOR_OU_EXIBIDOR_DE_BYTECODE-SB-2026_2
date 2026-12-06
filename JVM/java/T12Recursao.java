public class T12Recursao { static int prof=0; static int f(int n){ prof++; return f(n+1);} static int soma(int n){ return n==0?0:n+soma(n-1); }
  public static void main(String[] a){ System.out.println(soma(3000)); try{ f(0);}catch(StackOverflowError e){ System.out.println("estourou"); System.out.println(prof>1000); } System.out.println(soma(10)); } }
