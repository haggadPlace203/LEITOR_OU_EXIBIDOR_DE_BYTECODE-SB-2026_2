public class T08Formatos {
  public static void main(String[] a){
    System.out.println(15); System.out.println(-53); System.out.println(10000000000L); System.out.println(Long.MIN_VALUE); System.out.println(Integer.MIN_VALUE);
    System.out.println(1.5f); System.out.println(1.1); System.out.println(true); System.out.println('A'); System.out.println(); System.out.print("=>"); System.out.print(1); System.out.print('c'); System.out.print(2.0); System.out.print(false); System.out.println("<=");
    double[] ds={0.0,-0.0,100.0,1e7,1e-4,0.001,123456.789,1.0/3,2.0/3,1e21,1e22,4.9E-324,Double.MAX_VALUE,1.0/0,-1.0/0,0.0/0,12345678.9,9999999.0,0.1+0.2};
    for(double d:ds) System.out.println(d);
    float[] fs={0.0f,100f,1e7f,1e-4f,1.0f/3,Float.MIN_VALUE,Float.MAX_VALUE,1.0f/0,16777216f,0.1f+0.2f};
    for(float f:fs) System.out.println(f);
    Object o=Integer.valueOf(5); System.out.println(o); Object s="obj"; System.out.println(s);
    System.err.println("para o erro");
    System.out.println("} chave @0X0A@ \n segunda");
  }
}
