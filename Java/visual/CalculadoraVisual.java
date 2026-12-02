// Calculadora visual em Java (Swing).
// Executar: java CalculadoraVisual.java
// Teclado: números, + - * / ^ .  Enter (=)  Backspace (apagar)  Esc (limpar)  r (raiz)
import java.awt.BorderLayout;
import java.awt.Dimension;
import java.awt.Font;
import java.awt.GridLayout;
import java.awt.KeyboardFocusManager;
import java.awt.event.KeyEvent;
import java.math.BigDecimal;
import java.math.MathContext;
import javax.swing.BorderFactory;
import javax.swing.JButton;
import javax.swing.JFrame;
import javax.swing.JLabel;
import javax.swing.JPanel;
import javax.swing.SwingConstants;
import javax.swing.SwingUtilities;
import javax.swing.UIManager;

public class CalculadoraVisual {

    // Cada caractere é uma tecla; ROTULOS tem o texto mostrado no botão correspondente.
    static final String TECLAS = "C<r^789/456*123-0.=+";
    static final String[] ROTULOS = {
        "C", "←", "√", "^",
        "7", "8", "9", "÷",
        "4", "5", "6", "×",
        "1", "2", "3", "−",
        "0", ".", "=", "+",
    };
    static final int MAX_DIGITOS = 15;

    static class ErroCalculo extends RuntimeException {
        ErroCalculo(String mensagem) {
            super(mensagem);
        }
    }

    static double calcular(double a, char op, double b) {
        switch (op) {
            case '+': return a + b;
            case '-': return a - b;
            case '*': return a * b;
            case '/':
                if (b == 0) throw new ErroCalculo("Divisão por zero");
                return a / b;
            case '^': return Math.pow(a, b);
            default: throw new ErroCalculo("Operador inválido");
        }
    }

    static String formatar(double r) {
        if (Double.isNaN(r) || Double.isInfinite(r)) throw new ErroCalculo("Resultado inválido");
        if (r == Math.rint(r) && Math.abs(r) < 1e15) return Long.toString((long) r);
        BigDecimal arredondado = new BigDecimal(r).round(new MathContext(12)).stripTrailingZeros();
        boolean cientifico = Math.abs(r) >= 1e15 || Math.abs(r) < 1e-6;
        return cientifico ? arredondado.toString() : arredondado.toPlainString();
    }

    static char teclaDoCaractere(char ch) {
        if ("0123456789+-*/^.=".indexOf(ch) >= 0) return ch;
        switch (ch) {
            case ',': return '.';
            case '\n': case '\r': return '=';
            case '\b': return '<';
            case 27: case 'c': case 'C': return 'C';
            case 'r': case 'R': return 'r';
            default: return 0;
        }
    }

    /** Estado e regras da calculadora, sem nada de interface. */
    static class Calculadora {
        String visor;
        double acumulado;
        char operador;      // 0 = nenhum
        boolean substituir; // o próximo dígito substitui o visor
        boolean pronto;     // o visor contém um segundo operando digitado
        boolean erro;

        Calculadora() {
            limpar();
        }

        void limpar() {
            visor = "0";
            acumulado = 0;
            operador = 0;
            substituir = true;
            pronto = false;
            erro = false;
        }

        void pressionar(char tecla) {
            if (tecla == 'C') {
                limpar();
                return;
            }
            boolean ehDigito = Character.isDigit(tecla) || tecla == '.';
            if (erro) {
                if (!ehDigito) return;
                limpar();
            }
            try {
                if (ehDigito) digito(tecla);
                else if (tecla == '<') apagar();
                else if (tecla == 'r') raiz();
                else if (tecla == '=') igual();
                else operacao(tecla);
            } catch (ErroCalculo e) {
                visor = e.getMessage();
                erro = true;
            }
        }

        private void digito(char d) {
            if (substituir) {
                visor = d == '.' ? "0." : String.valueOf(d);
                substituir = false;
            } else if (d == '.') {
                if (!visor.contains(".")) visor += ".";
            } else if (visor.equals("0")) {
                visor = String.valueOf(d);
            } else if (visor.length() < MAX_DIGITOS) {
                visor += d;
            }
            pronto = true;
        }

        private void apagar() {
            if (substituir) return;
            visor = visor.substring(0, visor.length() - 1);
            if (visor.isEmpty() || visor.equals("-")) visor = "0";
        }

        private void mostrar(double r) {
            visor = formatar(r);
            substituir = true;
        }

        private void raiz() {
            double v = Double.parseDouble(visor);
            if (v < 0) throw new ErroCalculo("Raiz de negativo");
            mostrar(Math.sqrt(v));
            pronto = true;
        }

        private void operacao(char op) {
            if (operador != 0 && pronto) {
                double r = calcular(acumulado, operador, Double.parseDouble(visor));
                mostrar(r);
                acumulado = r;
            } else if (operador == 0) {
                acumulado = Double.parseDouble(visor);
            }
            operador = op;
            substituir = true;
            pronto = false;
        }

        private void igual() {
            if (operador == 0) return;
            double r = calcular(acumulado, operador, Double.parseDouble(visor));
            operador = 0;
            pronto = false;
            mostrar(r);
        }
    }

    public static void main(String[] args) {
        SwingUtilities.invokeLater(CalculadoraVisual::criarJanela);
    }

    static void criarJanela() {
        try {
            UIManager.setLookAndFeel(UIManager.getSystemLookAndFeelClassName());
        } catch (Exception e) {
            // Sem o visual do sistema, o Swing usa o padrão dele.
        }

        Calculadora calc = new Calculadora();

        JLabel visor = new JLabel("0", SwingConstants.RIGHT);
        visor.setFont(new Font("Segoe UI", Font.PLAIN, 34));
        visor.setPreferredSize(new Dimension(300, 70));
        visor.setBorder(BorderFactory.createEmptyBorder(0, 8, 0, 8));
        Runnable atualizar = () -> visor.setText(calc.visor);

        JPanel teclado = new JPanel(new GridLayout(5, 4, 4, 4));
        teclado.setPreferredSize(new Dimension(300, 320));
        for (int i = 0; i < TECLAS.length(); i++) {
            char tecla = TECLAS.charAt(i);
            JButton botao = new JButton(ROTULOS[i]);
            botao.setFont(new Font("Segoe UI", Font.PLAIN, 20));
            botao.setFocusable(false);
            botao.addActionListener(e -> {
                calc.pressionar(tecla);
                atualizar.run();
            });
            teclado.add(botao);
        }

        KeyboardFocusManager.getCurrentKeyboardFocusManager().addKeyEventDispatcher(e -> {
            if (e.getID() != KeyEvent.KEY_TYPED) return false;
            char tecla = teclaDoCaractere(e.getKeyChar());
            if (tecla == 0) return false;
            calc.pressionar(tecla);
            atualizar.run();
            return true;
        });

        JPanel conteudo = new JPanel(new BorderLayout(0, 8));
        conteudo.setBorder(BorderFactory.createEmptyBorder(10, 10, 10, 10));
        conteudo.add(visor, BorderLayout.NORTH);
        conteudo.add(teclado, BorderLayout.CENTER);

        JFrame janela = new JFrame("Calculadora Java");
        janela.setDefaultCloseOperation(JFrame.EXIT_ON_CLOSE);
        janela.setContentPane(conteudo);
        janela.setResizable(false);
        janela.pack();
        janela.setLocationRelativeTo(null);
        janela.setVisible(true);
    }
}
