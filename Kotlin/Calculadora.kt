// Calculadora de terminal em Kotlin.
// Uso: digite "2 + 3", "10 / 4", "2 ^ 8", "sqrt 9" ou "sair".
import kotlin.math.pow
import kotlin.math.sqrt

fun calcular(a: Double, op: String, b: Double): Double = when (op) {
    "+" -> a + b
    "-" -> a - b
    "*" -> a * b
    "/" -> if (b == 0.0) throw IllegalArgumentException("divisão por zero") else a / b
    "^" -> a.pow(b)
    else -> throw IllegalArgumentException("operador desconhecido: $op")
}

fun raiz(a: Double): Double {
    require(a >= 0) { "raiz de número negativo" }
    return sqrt(a)
}

fun numero(texto: String): Double =
    texto.toDoubleOrNull() ?: throw IllegalArgumentException("número inválido: $texto")

fun avaliar(linha: String): Double {
    val partes = linha.split(Regex("\\s+"))
    return when {
        partes.size == 2 && partes[0] == "sqrt" -> raiz(numero(partes[1]))
        partes.size == 3 -> calcular(numero(partes[0]), partes[1], numero(partes[2]))
        else -> throw IllegalArgumentException("formato inválido (use: a op b  ou  sqrt a)")
    }
}

fun main() {
    println("Calculadora Kotlin — operações: + - * / ^ sqrt | 'sair' para sair")
    while (true) {
        print("> ")
        val linha = readlnOrNull()?.trim() ?: break
        if (linha == "sair") break
        if (linha.isEmpty()) continue
        try {
            println("= ${avaliar(linha)}")
        } catch (e: IllegalArgumentException) {
            println("Erro: ${e.message}")
        }
    }
}
