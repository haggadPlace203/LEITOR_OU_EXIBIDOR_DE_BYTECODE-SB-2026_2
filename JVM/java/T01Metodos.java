public class T01Metodos {
  int v; int dobro(int x){return x*2;}
  static class P{ int f(){return 1;} int g(){return f()*10;} private int h(){return 7;} int usaH(){return h();} }
  static class F extends P{ @Override int f(){return 2;} int h(){return 99;} int sup(){ return super.f()+f(); } }
  interface I{ int g(); default int dobra(){ return g()*2; } }
  static class C implements I{ public int g(){return 8;} }
  static abstract class Forma{ abstract double area(); public String toString(){ return "area=" + area(); } }
  static class Quad extends Forma{ double l; Quad(double l){this.l=l;} double area(){return l*l;} }
  void mostra(){ System.out.println(v); }
  public static void main(String[] a){
    T01Metodos o=new T01Metodos(); System.out.println(o.dobro(21)); o.v=7; System.out.println(o.v); o.mostra();
    P p=new F(); System.out.println(p.g()); System.out.println(p.usaH()); System.out.println(new F().sup());
    I i=new C(); System.out.println(i.g()); System.out.println(i.dobra());
    Forma[] fs={new Quad(2), new Quad(1.5)}; for(Forma f:fs) System.out.println(f);
  }
}
