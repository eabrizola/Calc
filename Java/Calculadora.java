// Calculadora de terminal em Java.
// Uso: digite "2 + 3", "10 / 4", "2 ^ 8", "sqrt 9" ou "sair".
import java.util.Scanner;

public class Calculadora {

    static double calcular(double a, String op, double b) {
        switch (op) {
            case "+": return a + b;
            case "-": return a - b;
            case "*": return a * b;
            case "/":
                if (b == 0) throw new IllegalArgumentException("divisão por zero");
                return a / b;
            case "^": return Math.pow(a, b);
            default: throw new IllegalArgumentException("operador desconhecido: " + op);
        }
    }

    static double raiz(double a) {
        if (a < 0) throw new IllegalArgumentException("raiz de número negativo");
        return Math.sqrt(a);
    }

    static double numero(String texto) {
        try {
            return Double.parseDouble(texto);
        } catch (NumberFormatException e) {
            throw new IllegalArgumentException("número inválido: " + texto);
        }
    }

    static double avaliar(String linha) {
        String[] partes = linha.split("\\s+");
        if (partes.length == 2 && partes[0].equals("sqrt")) return raiz(numero(partes[1]));
        if (partes.length == 3) return calcular(numero(partes[0]), partes[1], numero(partes[2]));
        throw new IllegalArgumentException("formato inválido (use: a op b  ou  sqrt a)");
    }

    public static void main(String[] args) {
        System.out.println("Calculadora Java — operações: + - * / ^ sqrt | 'sair' para sair");
        Scanner sc = new Scanner(System.in);
        while (true) {
            System.out.print("> ");
            if (!sc.hasNextLine()) break;
            String linha = sc.nextLine().trim();
            if (linha.equals("sair")) break;
            if (linha.isEmpty()) continue;
            try {
                System.out.println("= " + avaliar(linha));
            } catch (IllegalArgumentException e) {
                System.out.println("Erro: " + e.getMessage());
            }
        }
    }
}
