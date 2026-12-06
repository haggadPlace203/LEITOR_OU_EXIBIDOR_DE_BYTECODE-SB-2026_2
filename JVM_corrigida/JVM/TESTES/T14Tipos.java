public class T14Tipos {
  static class A{} static class B extends A implements I{} static class Z{} interface I{}
  static String d(Object o){ return (o instanceof A)+","+(o instanceof B)+","+(o instanceof I)+","+(o instanceof Z)+","+(o instanceof String)+","+(o instanceof Object); }
  public static void main(String[] x){
    System.out.println(d(new A())); System.out.println(d(new B())); System.out.println(d(new Z())); System.out.println(d("s")); System.out.println(d(null));
    Object arr=new int[1]; System.out.println(arr instanceof int[]); System.out.println(arr instanceof long[]); Object sa=new B[1]; System.out.println(sa instanceof A[]); System.out.println(sa instanceof Z[]);
    A a=new B(); B b=(B)a; System.out.println(b!=null);
    try{ B w=(B)new A(); }catch(ClassCastException e){ System.out.println("CCE"); }
    Object o=new Z(); System.out.println(o.equals(o)); System.out.println(o.equals(new Z())); System.out.println(o.hashCode()==o.hashCode());
  }
}
