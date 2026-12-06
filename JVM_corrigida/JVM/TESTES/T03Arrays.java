public class T03Arrays {
  static int soma(int[] v){ int s=0; for(int x:v) s+=x; return s; }
  static void ordena(int[] v){ for(int i=0;i<v.length;i++) for(int j=0;j+1<v.length-i;j++) if(v[j]>v[j+1]){int t=v[j];v[j]=v[j+1];v[j+1]=t;} }
  public static void main(String[] a){
    System.out.println(a.length);
    int[] v={5,3,9,1}; System.out.println(v.length); System.out.println(soma(v)); ordena(v); for(int x:v) System.out.print(x+" "); System.out.println();
    long[] l=new long[3]; l[2]=1L<<40; System.out.println(l[2]); System.out.println(l[0]);
    double[] d={1.5,2.5}; System.out.println(d[0]+d[1]);
    float[] f=new float[2]; f[1]=0.1f; System.out.println(f[1]);
    byte[] b=new byte[1]; b[0]=(byte)130; System.out.println(b[0]);
    char[] c={'o','l','a'}; System.out.println(c); System.out.println(c[1]);
    short[] s={(short)40000}; System.out.println(s[0]);
    boolean[] z=new boolean[2]; z[1]=true; System.out.println(z[0]); System.out.println(z[1]);
    String[] n=new String[2]; n[0]="x"; System.out.println(n[0]+n[1]);
    int[][] m=new int[3][4]; m[2][3]=7; System.out.println(m.length+" "+m[0].length+" "+m[2][3]);
    int[][][] q=new int[2][3][]; System.out.println(q[1][2]==null);
    int[] copia=v.clone(); copia[0]=100; System.out.println(v[0]); System.out.println(copia[0]);
    int[] dst=new int[6]; System.arraycopy(v,0,dst,2,4); for(int x:dst) System.out.print(x); System.out.println();
    System.out.println(new int[0].length);
    try{ System.out.println(v[4]); }catch(ArrayIndexOutOfBoundsException e){ System.out.println("fora: "+e.getMessage()); }
    try{ v[-1]=0; }catch(IndexOutOfBoundsException e){ System.out.println("fora2"); }
    try{ int[] neg=new int[-2]; }catch(NegativeArraySizeException e){ System.out.println("negativo"); }
    try{ Object[] o=new String[1]; o[0]=new Object(); }catch(ArrayStoreException e){ System.out.println("store"); }
    try{ int[] nulo=null; System.out.println(nulo.length); }catch(NullPointerException e){ System.out.println("nulo"); }
    System.out.println(v[v.length-1]);
  }
}
