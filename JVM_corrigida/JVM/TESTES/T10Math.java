public class T10Math {
  public static void main(String[] a){
    System.out.println(Math.max(3,9)); System.out.println(Math.abs(-4)); System.out.println(Math.sqrt(16.0)); System.out.println(Math.min(2L,-2L)); System.out.println(Math.abs(-2.5)); System.out.println(Math.abs(-2.5f));
    System.out.println(Math.pow(2,10)); System.out.println(Math.floor(-1.5)); System.out.println(Math.ceil(-1.5)); System.out.println(Math.round(2.5)); System.out.println(Math.round(-2.5)); System.out.println(Math.round(1.4f));
    System.out.println(Math.sqrt(2)); System.out.println(Math.sin(0)); System.out.println(Math.cos(0)); System.out.println(Math.log10(1000)); System.out.println(Math.PI); System.out.println(Math.max(-0.0,0.0));
    System.out.println(StrictMath.sqrt(9)); System.out.println(Math.abs(Integer.MIN_VALUE)); double r=Math.random(); System.out.println(r>=0&&r<1);
    System.out.println(Integer.parseInt("-123")+1); System.out.println(Long.parseLong("9000000000")); System.out.println(Double.parseDouble("2.5")*2); System.out.println(Integer.MAX_VALUE);
    Integer i1=100,i2=100,i3=1000,i4=1000; System.out.println(i1==i2); System.out.println(i3==i4); System.out.println(i3.equals(i4)); System.out.println(i3+i4);
    System.out.println(Integer.toString(42)+Integer.toBinaryString(5)+Integer.toHexString(-1));
    System.out.println(Character.isDigit('7')); System.out.println(Character.toUpperCase('q'));
  }
}
