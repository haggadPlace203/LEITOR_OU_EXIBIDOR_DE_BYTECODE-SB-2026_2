public class T09Numeros {
  public static void main(String[] a){
    int m=Integer.MIN_VALUE; int d=-1; System.out.println(m/d); System.out.println(m%d);
    long M=Long.MIN_VALUE; long D=-1; System.out.println(M/D); System.out.println(M%D);
    double n=0.0/0.0; double g=1e30; System.out.println((int)n); System.out.println((int)g); System.out.println((int)-g); System.out.println((long)n); System.out.println((long)g); System.out.println((long)-g);
    float fn=0f/0f; float fg=1e30f; System.out.println((int)fn); System.out.println((int)fg); System.out.println((long)-fg);
    System.out.println((int)-2.9); System.out.println((char)65601); System.out.println((byte)511);
    int x=Integer.MAX_VALUE; System.out.println(x+1); System.out.println(-m); System.out.println(x*x); System.out.println(1<<33); System.out.println(-16>>>28); System.out.println(-16>>2);
    long y=Long.MAX_VALUE; System.out.println(y+1); System.out.println(y*3); System.out.println(-1L<<63); System.out.println(-1L>>>1);
    System.out.println(7.5%2); System.out.println(-7/2); System.out.println(-7%2);
  }
}
