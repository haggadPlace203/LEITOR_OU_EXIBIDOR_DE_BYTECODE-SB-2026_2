public class T16ToString {
  static class P{ String n; int i; P(String n,int i){this.n=n;this.i=i;} public String toString(){ return n+"("+i+")"; }
    public boolean equals(Object o){ return o instanceof P && ((P)o).n.equals(n); } public int hashCode(){ return n.hashCode(); } }
  public static void main(String[] a){
    P p=new P("Ana",30); System.out.println(p); System.out.println("p="+p); System.out.println(String.valueOf(p)); StringBuilder sb=new StringBuilder(); sb.append(p); System.out.println(sb);
    System.out.println(p.equals(new P("Ana",1))); System.out.println(p.hashCode()); Object o=p; System.out.println(o.toString());
  }
}
