public class T11Objetos {
  static class No{ int v; No prox; No(int v,No p){this.v=v;this.prox=p;} }
  public static void main(String[] a){
    for(int i=0;i<3000;i++){ new T11Objetos(); }
    No l=null; for(int i=0;i<1000;i++) l=new No(i,l);
    long s=0; for(No n=l;n!=null;n=n.prox) s+=n.v; System.out.println(s);
    for(int i=0;i<400;i++){ String t="n"+i; if(i==399) System.out.println(t); }
  }
}
