package pacote;
import pacote.util.Contador;
public class Principal {
    public static void main(String[] args) { Contador c = new Contador(); c.inc(); c.inc(); System.out.println(c.valor() + " " + Contador.total); System.out.println(c); System.out.println(c.getClass().getName()); }
}
