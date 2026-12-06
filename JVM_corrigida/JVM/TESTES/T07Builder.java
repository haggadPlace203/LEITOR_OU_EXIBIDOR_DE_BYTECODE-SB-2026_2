public class T07Builder {
  public static void main(String[] a){
    StringBuilder sb=new StringBuilder("ini-"); sb.append(1.5).append(2.5f).append('|').append(10L).append(true).append((Object)null).append((String)null).append(new char[]{'h','i'}).append((byte)-1);
    System.out.println(sb.toString()); System.out.println(sb); System.out.println(sb.length()); System.out.println(sb.charAt(0));
    StringBuilder r=new StringBuilder(); r.append("abc").reverse(); System.out.println(r); r.insert(0,"<").append(">"); System.out.println(r); r.setCharAt(0,'['); r.deleteCharAt(r.length()-1); System.out.println(r); r.delete(0,2); System.out.println(r);
    StringBuilder c=new StringBuilder(100); c.append(c.length()); System.out.println(c);
    StringBuffer bf=new StringBuffer("b"); bf.append(2); System.out.println(bf);
  }
}
