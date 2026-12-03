// codigo: 1
class Z { static int zero() { return 0; } static int v = 1 / zero(); }
public class NaoCapturadaClinit {
    public static void main(String[] args) { System.out.println("antes"); System.out.println(Z.v); }
}
