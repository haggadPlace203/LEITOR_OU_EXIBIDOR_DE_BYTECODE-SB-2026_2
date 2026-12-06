public class T15Enum {
  enum Cor{VERDE,AMARELO,AZUL}
  public static void main(String[] a){
    Cor c=Cor.AZUL; System.out.println(c); System.out.println(c.ordinal()); System.out.println(c.name()); System.out.println(c==Cor.AZUL);
    for(Cor k:Cor.values()) System.out.print(k+" "); System.out.println(Cor.values().length);
    switch(c){ case VERDE: System.out.println(1); break; case AZUL: System.out.println(3); break; default: System.out.println(0); }
    System.out.println(Cor.valueOf("AMARELO").ordinal());
  }
}
