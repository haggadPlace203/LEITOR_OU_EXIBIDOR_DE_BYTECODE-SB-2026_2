import java.util.Arrays;

public class StringBuilder {
    private char[] buffer;
    private int tamanho;

    public StringBuilder() {
        this.buffer = new char[16];
        this.tamanho = 0;
    }

    public StringBuilder(String textoInicial) {
        this();
        append(textoInicial);
    }

    public StringBuilder append(String texto) {
        if (texto == null) {
            return append("null");
        }
        int len = texto.length();
        garantirCapacidade(tamanho + len);
        
        for (int i = 0; i < len; i++) {
            buffer[tamanho++] = texto.charAt(i);
        }
        return this;
    }

    // Converte int para chars manualmente (sem chamar String.valueOf)
    public StringBuilder append(int numero) {
        if (numero == 0) {
            return append('0');
        }
        if (numero == Integer.MIN_VALUE) {
            return append("-2147483648");
        }
        if (numero < 0) {
            append('-');
            numero = -numero;
        }

        char[] temp = new char[10];
        int i = 0;
        while (numero > 0) {
            temp[i++] = (char) ('0' + (numero % 10));
            numero /= 10;
        }

        garantirCapacidade(tamanho + i);
        while (i > 0) {
            buffer[tamanho++] = temp[--i];
        }
        return this;
    }

    public StringBuilder append(char c) {
        garantirCapacidade(tamanho + 1);
        buffer[tamanho++] = c;
        return this;
    }

    public StringBuilder reverse() {
        int esquerda = 0;
        int direita = tamanho - 1;
        while (esquerda < direita) {
            char temp = buffer[esquerda];
            buffer[esquerda] = buffer[direita];
            buffer[direita] = temp;
            esquerda++;
            direita--;
        }
        return this;
    }

    private void garantirCapacidade(int capacidadeMinima) {
        if (capacidadeMinima > buffer.length) {
            int novaCapacidade = buffer.length * 2;
            if (novaCapacidade < capacidadeMinima) {
                novaCapacidade = capacidadeMinima;
            }
            buffer = Arrays.copyOf(buffer, novaCapacidade);
        }
    }

    public int length() {
        return tamanho;
    }

    @Override
    public String toString() {
        return new String(buffer, 0, tamanho);
    }

    public static void main(String[] args) {
        StringBuilder sb = new StringBuilder("Olá");
        sb.append(", ").append("Java! ").append(2026);
        
        // SEM operador '+' para não invocar java/lang/StringBuilder
        System.out.print("Resultado: ");
        System.out.println(sb.toString());
        
        sb.reverse();
        System.out.print("Invertido: ");
        System.out.println(sb.toString());
    }
}
