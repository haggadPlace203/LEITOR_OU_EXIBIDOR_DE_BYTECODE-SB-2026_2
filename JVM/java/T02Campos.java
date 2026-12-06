public class T02Campos {
  static int c=10; static long L=5000000000L; static double D; static String S="ini"; static int[] tab;
  static final int K=3;
  static { tab=new int[K]; tab[1]=42; D=2.5; }
  static void inc(){c++;}
  static class Base{ int x=1; static int n; Base(){n++;} }
  static class Der extends Base{ int x=2; int base(){return super.x;} }
  long a; double b; boolean z; char ch; byte by; short sh; float fl; String nome; Object ref;
  public static void main(String[] args){
    System.out.println(c); inc(); inc(); System.out.println(c);
    System.out.println(L); L+=1; System.out.println(L); System.out.println(D); System.out.println(S); S=S+"-fim"; System.out.println(S);
    System.out.println(tab[1]);
    Der d=new Der(); new Base(); System.out.println(d.x); System.out.println(d.base()); System.out.println(((Base)d).x); System.out.println(Base.n);
    T02Campos t=new T02Campos();
    System.out.println(t.a); System.out.println(t.b); System.out.println(t.z); System.out.println(t.nome); System.out.println(t.ref);
    t.a=-7L; t.b=1.25; t.z=true; t.ch='Q'; t.by=(byte)200; t.sh=(short)70000; t.fl=3.5f; t.nome="Ana";
    System.out.println(t.a); System.out.println(t.b); System.out.println(t.z); System.out.println(t.ch); System.out.println(t.by); System.out.println(t.sh); System.out.println(t.fl); System.out.println(t.nome);
  }
}
