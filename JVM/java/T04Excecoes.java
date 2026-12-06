public class T04Excecoes {
  static class MinhaExc extends Exception{ int cod; MinhaExc(String m,int c){super(m);cod=c;} }
  static class Outra extends RuntimeException{ public String getMessage(){return "personalizada";} }
  static void lanca(int k) throws MinhaExc{ if(k>0) throw new MinhaExc("erro "+k,k); }
  static int fundo(int n){ return n==0 ? 1/n : fundo(n-1); }
  static int comFinally(){ int x=0; try{ x=1; return x; } finally { System.out.println("finally"); } }
  public static void main(String[] a){
    try{ int z=0; System.out.println(1/z);}catch(ArithmeticException e){ System.out.println("capturado: "+e.getMessage()); }
    try{ long z=0; System.out.println(1L%z);}catch(RuntimeException e){ System.out.println(e); }
    try{ lanca(3);}catch(MinhaExc e){ System.out.println(e.getMessage()+" "+e.cod); }
    try{ fundo(20);}catch(Exception e){ System.out.println("de longe"); }
    System.out.println(comFinally());
    try{ try{ throw new Outra(); } finally{ System.out.println("interno"); } }catch(Outra e){ System.out.println(e.getMessage()); System.out.println(e); }
    try{ throw new IllegalStateException(); }catch(IllegalArgumentException e){ System.out.println("errado"); }catch(IllegalStateException e){ System.out.println(e); }
    try{ Object o="s"; Integer i=(Integer)o; }catch(ClassCastException e){ System.out.println("cast"); }
    try{ String s=null; s.length(); }catch(Exception e){ System.out.println("npe"); }
    try{ Integer.parseInt("AAAA"); }catch(NumberFormatException e){ System.out.println(e.getMessage()); }
    try{ throw new Error("grave"); }catch(Throwable t){ System.out.println(t); }
    try{ try{ lanca(1);}catch(MinhaExc e){ throw new RuntimeException("embrulho",e);} }catch(RuntimeException e){ System.out.println(e.getMessage()+" / "+e.getCause().getMessage()); }
    for(int i=0;i<500;i++){ try{ lanca(1);}catch(MinhaExc e){} }
    System.out.println("fim");
  }
}
