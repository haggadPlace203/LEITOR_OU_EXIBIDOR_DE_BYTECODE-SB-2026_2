public class T06Textos {
  static void p(String s){ String x="outra"; System.out.println(s); }
  static String cumprimento(String n){ return "oi " + n; }
  public static void main(String[] a){
    String s="abc"; p("ola"); Aux06.mostra("do-main"); System.out.println(Aux06.devolve());
    System.out.println(s.length()); System.out.println(s.equals("abc")); System.out.println(s.equals("abd")); System.out.println(s=="abc");
    String t=new String("abc"); System.out.println(s==t); System.out.println(s.equals(t)); System.out.println(t.intern()==s);
    System.out.println(s.charAt(1)); System.out.println(s.hashCode()); System.out.println(s.isEmpty()); System.out.println(s.indexOf('c')); System.out.println(s.indexOf("bc")); System.out.println(s.substring(1)); System.out.println(s.substring(0,2));
    System.out.println(s.compareTo("abd")); System.out.println(s.toUpperCase()); System.out.println("  x ".trim()+"|"); System.out.println(s.contains("b")); System.out.println(s.startsWith("ab")); System.out.println(s.endsWith("bc")); System.out.println(s.concat("def")); System.out.println(s.replace('a','z'));
    System.out.println("AbC".equalsIgnoreCase("aBc")); System.out.println("Banana".lastIndexOf('a')); System.out.println("AbC".toLowerCase());
    System.out.println("ação".length()); System.out.println("ação"); System.out.println("ação".charAt(1));
    switch(s){case "a": System.out.println(1);break; case "abc": System.out.println(2);break; default: System.out.println(3);}
    System.out.println(cumprimento("Carlos"));
    System.out.println(String.valueOf(3.0)+String.valueOf('c')+String.valueOf(true)+String.valueOf(7L));
    for(char c: "xyz".toCharArray()) System.out.print((int)c+";"); System.out.println();
    String n=null; System.out.println("v="+n); System.out.println(n);
    try{ s.charAt(10);}catch(StringIndexOutOfBoundsException e){ System.out.println("indice"); }
    String ac=""; for(int i=0;i<600;i++) ac+="a"; System.out.println(ac.length());
  }
}
class Aux06 { static String z="zzz"; static void mostra(String s){ String x="outra"; System.out.println(s); } static String devolve(){ return "veio-de-fora"; } }
