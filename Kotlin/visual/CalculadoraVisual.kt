// Calculadora visual em Kotlin (Swing).
// Compilar: kotlinc CalculadoraVisual.kt -include-runtime -d calculadora_visual.jar
// Executar: java -jar calculadora_visual.jar
// Teclado: números, + - * / ^ .  Enter (=)  Backspace (apagar)  Esc (limpar)  r (raiz)
import java.awt.BorderLayout
import java.awt.Dimension
import java.awt.Font
import java.awt.GridLayout
import java.awt.KeyboardFocusManager
import java.awt.event.KeyEvent
import java.math.BigDecimal
import java.math.MathContext
import javax.swing.BorderFactory
import javax.swing.JButton
import javax.swing.JFrame
import javax.swing.JLabel
import javax.swing.JPanel
import javax.swing.SwingConstants
import javax.swing.SwingUtilities
import javax.swing.UIManager
import kotlin.math.abs
import kotlin.math.pow
import kotlin.math.sqrt

// Cada caractere é uma tecla; ROTULOS tem o texto mostrado no botão correspondente.
const val TECLAS = "C<r^789/456*123-0.=+"
val ROTULOS = listOf(
    "C", "←", "√", "^",
    "7", "8", "9", "÷",
    "4", "5", "6", "×",
    "1", "2", "3", "−",
    "0", ".", "=", "+",
)
const val MAX_DIGITOS = 15

class ErroCalculo(mensagem: String) : Exception(mensagem)

fun calcular(a: Double, op: Char, b: Double): Double = when (op) {
    '+' -> a + b
    '-' -> a - b
    '*' -> a * b
    '/' -> if (b == 0.0) throw ErroCalculo("Divisão por zero") else a / b
    '^' -> a.pow(b)
    else -> throw ErroCalculo("Operador inválido")
}

fun formatar(r: Double): String {
    if (!r.isFinite()) throw ErroCalculo("Resultado inválido")
    if (r == Math.rint(r) && abs(r) < 1e15) return r.toLong().toString()
    val arredondado = BigDecimal(r).round(MathContext(12)).stripTrailingZeros()
    val cientifico = abs(r) >= 1e15 || abs(r) < 1e-6
    return if (cientifico) arredondado.toString() else arredondado.toPlainString()
}

fun teclaDoCaractere(ch: Char): Char? = when (ch) {
    in "0123456789+-*/^.=" -> ch
    ',' -> '.'
    '\n', '\r' -> '='
    '\b' -> '<'
    '\u001b', 'c', 'C' -> 'C'
    'r', 'R' -> 'r'
    else -> null
}

/** Estado e regras da calculadora, sem nada de interface. */
class Calculadora {
    var visor = "0"
        private set
    private var acumulado = 0.0
    private var operador: Char? = null
    private var substituir = true // o próximo dígito substitui o visor
    private var pronto = false    // o visor contém um segundo operando digitado
    private var erro = false

    fun limpar() {
        visor = "0"
        acumulado = 0.0
        operador = null
        substituir = true
        pronto = false
        erro = false
    }

    fun pressionar(tecla: Char) {
        if (tecla == 'C') return limpar()
        val ehDigito = tecla.isDigit() || tecla == '.'
        if (erro) {
            if (!ehDigito) return
            limpar()
        }
        try {
            when {
                ehDigito -> digito(tecla)
                tecla == '<' -> apagar()
                tecla == 'r' -> raiz()
                tecla == '=' -> igual()
                else -> operacao(tecla)
            }
        } catch (e: ErroCalculo) {
            visor = e.message ?: "Erro"
            erro = true
        }
    }

    private fun digito(d: Char) {
        when {
            substituir -> {
                visor = if (d == '.') "0." else d.toString()
                substituir = false
            }
            d == '.' -> if ('.' !in visor) visor += "."
            visor == "0" -> visor = d.toString()
            visor.length < MAX_DIGITOS -> visor += d
        }
        pronto = true
    }

    private fun apagar() {
        if (substituir) return
        visor = visor.dropLast(1)
        if (visor.isEmpty() || visor == "-") visor = "0"
    }

    private fun mostrar(r: Double) {
        visor = formatar(r)
        substituir = true
    }

    private fun raiz() {
        val v = visor.toDouble()
        if (v < 0) throw ErroCalculo("Raiz de negativo")
        mostrar(sqrt(v))
        pronto = true
    }

    private fun operacao(op: Char) {
        val atual = operador
        if (atual != null && pronto) {
            val r = calcular(acumulado, atual, visor.toDouble())
            mostrar(r)
            acumulado = r
        } else if (atual == null) {
            acumulado = visor.toDouble()
        }
        operador = op
        substituir = true
        pronto = false
    }

    private fun igual() {
        val atual = operador ?: return
        val r = calcular(acumulado, atual, visor.toDouble())
        operador = null
        pronto = false
        mostrar(r)
    }
}

fun criarJanela() {
    try {
        UIManager.setLookAndFeel(UIManager.getSystemLookAndFeelClassName())
    } catch (e: Exception) {
        // Sem o visual do sistema, o Swing usa o padrão dele.
    }

    val calc = Calculadora()

    val visor = JLabel("0", SwingConstants.RIGHT).apply {
        font = Font("Segoe UI", Font.PLAIN, 34)
        preferredSize = Dimension(300, 70)
        border = BorderFactory.createEmptyBorder(0, 8, 0, 8)
    }
    fun apertar(tecla: Char) {
        calc.pressionar(tecla)
        visor.text = calc.visor
    }

    val teclado = JPanel(GridLayout(5, 4, 4, 4)).apply { preferredSize = Dimension(300, 320) }
    TECLAS.forEachIndexed { i, tecla ->
        teclado.add(JButton(ROTULOS[i]).apply {
            font = Font("Segoe UI", Font.PLAIN, 20)
            isFocusable = false
            addActionListener { apertar(tecla) }
        })
    }

    KeyboardFocusManager.getCurrentKeyboardFocusManager().addKeyEventDispatcher { e ->
        val tecla = if (e.id == KeyEvent.KEY_TYPED) teclaDoCaractere(e.keyChar) else null
        if (tecla != null) apertar(tecla)
        tecla != null
    }

    val conteudo = JPanel(BorderLayout(0, 8)).apply {
        border = BorderFactory.createEmptyBorder(10, 10, 10, 10)
        add(visor, BorderLayout.NORTH)
        add(teclado, BorderLayout.CENTER)
    }

    JFrame("Calculadora Kotlin").apply {
        defaultCloseOperation = JFrame.EXIT_ON_CLOSE
        contentPane = conteudo
        isResizable = false
        pack()
        setLocationRelativeTo(null)
        isVisible = true
    }
}

fun main() = SwingUtilities.invokeLater(::criarJanela)
