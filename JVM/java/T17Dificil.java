public class T17Dificil {
  static class Pai{ static { System.out.println("clinit Pai"); } static int p=5; { System.out.println("bloco de instancia"); } Pai(){ System.out.println("ctor Pai " + nome()); } String nome(){ return "pai"; } }
  static class Filho extends Pai{ static { System.out.println("clinit Filho"); } String n="filho"; Filho(){ super(); System.out.println("ctor Filho " + nome()); } String nome(){ return n; } }
  interface Fala{ int LIMITE=Integer.parseInt("77"); static int quatro(){return 4;} default String oi(){return "oi";} }
  static class Mudo implements Fala{ public String oi(){ return "<" + Fala.super.oi() + ">"; } }
  class Interno{ int le(){ return campo*2; } }
  int campo=21; long contador; long[] la={1,2}; int[] ia={1,2}; static long sl;
  static int varargs(int... v){ return v.length; }
  static <T extends Comparable<T>> T maior(T a, T b){ return a.compareTo(b)>0?a:b; }
  static class Caixa<T>{ T v; Caixa(T v){this.v=v;} T get(){return v;} }
  static class Par implements Comparable<Par>{ int k; Par(int k){this.k=k;} public int compareTo(Par o){ return k-o.k; } public String toString(){ return "Par"+k; } }
  static int explode(){ throw new RuntimeException("boom"); }
  static String fin(){ int i=0; while(true){ try{ i++; if(i<3) continue; if(i==4) break; } finally{ System.out.println("f"+i); } } return "saiu"+i; }
  @SuppressWarnings("finally") static int engole(){ try{ explode(); } finally{ return 9; } }
  public static void main(String[] args){
    System.out.println("inicio"); new Filho(); new Filho(); System.out.println(Filho.p);
    System.out.println(Fala.LIMITE); System.out.println(Fala.quatro()); System.out.println(new Mudo().oi());
    T17Dificil t=new T17Dificil(); T17Dificil.Interno in=t.new Interno(); System.out.println(in.le());
    t.contador++; t.contador+=5; long q=t.contador++; System.out.println(q+" "+t.contador);
    t.la[1]++; t.la[0]+=100; long r=t.la[1]=50; System.out.println(t.la[0]+" "+t.la[1]+" "+r);
    t.ia[1]++; t.ia[0]+=100; int s=t.ia[1]=50; System.out.println(t.ia[0]+" "+t.ia[1]+" "+s);
    sl+=3; System.out.println(sl++); System.out.println(++sl);
    int big=0; for(int i=0;i<5;i++) big+=1000; System.out.println(big); big-=40000; System.out.println(big);
    System.out.println(varargs()+varargs(1,2,3));
    System.out.println(maior("abc","abd")); System.out.println(maior(3,9)); System.out.println(maior(new Par(2),new Par(1)));
    Caixa<Integer> c=new Caixa<>(41); System.out.println(c.get()+1); Caixa<String> cs=new Caixa<>("z"); System.out.println(cs.get().length());
    try{ int y=1+2*explode(); }catch(RuntimeException e){ System.out.println(e.getMessage()); }
    try{ System.out.println("a"+explode()); }catch(RuntimeException e){ System.out.println(e); }
    System.out.println(fin()); System.out.println(engole());
    Runnable an=new Runnable(){ int n=3; public void run(){ System.out.println("anonima "+n+" "+t.campo); } }; an.run();
    final int fixo=big; class Local{ int dobro(){ return fixo*2; } } System.out.println(new Local().dobro());
    synchronized(t){ System.out.println("sync"); }
    assert big>0 : "nao roda sem -ea";
    fora: for(int i=0;i<5;i++){ for(int j=0;j<5;j++){ if(j==3) continue fora; if(i==2) break fora; } System.out.print(i); } System.out.println();
    double nan=0.0/0.0; System.out.println(nan<1); System.out.println(nan>1); System.out.println(nan==nan);
    char ch='a'; ch++; System.out.println(ch); System.out.println(ch+1); System.out.println((char)(ch+1));
    Object[] mix={1, 2L, 3.5, 4.5f, 'c', true, "s", (byte)7, (short)8, new Par(3), null}; for(Object o:mix) System.out.print(o+";"); System.out.println();
    Number num=(Number)mix[2]; System.out.println(num.intValue()); System.out.println(t.getClass().getName()); System.out.println(t.getClass().getSimpleName());
    Integer nulo=null; try{ int v=nulo; }catch(NullPointerException e){ System.out.println("unboxing"); }
    System.out.println(Math.floorDiv(-7,2)); System.out.println(Math.floorMod(-7,2));
    System.exit(3);
  }
}
