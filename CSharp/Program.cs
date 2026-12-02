// Calculadora de terminal em C#.
// Uso: digite "2 + 3", "10 / 4", "2 ^ 8", "sqrt 9" ou "sair".
using System.Globalization;

static double Calcular(double a, string op, double b) => op switch
{
    "+" => a + b,
    "-" => a - b,
    "*" => a * b,
    "/" => b == 0 ? throw new ArgumentException("divisão por zero") : a / b,
    "^" => Math.Pow(a, b),
    _ => throw new ArgumentException($"operador desconhecido: {op}"),
};

static double Raiz(double a) =>
    a < 0 ? throw new ArgumentException("raiz de número negativo") : Math.Sqrt(a);

static double Numero(string texto) =>
    double.TryParse(texto, NumberStyles.Float, CultureInfo.InvariantCulture, out var n)
        ? n
        : throw new ArgumentException($"número inválido: {texto}");

static double Avaliar(string linha)
{
    var partes = linha.Split(' ', StringSplitOptions.RemoveEmptyEntries);
    if (partes.Length == 2 && partes[0] == "sqrt") return Raiz(Numero(partes[1]));
    if (partes.Length == 3) return Calcular(Numero(partes[0]), partes[1], Numero(partes[2]));
    throw new ArgumentException("formato inválido (use: a op b  ou  sqrt a)");
}

Console.WriteLine("Calculadora C# — operações: + - * / ^ sqrt | 'sair' para sair");
while (true)
{
    Console.Write("> ");
    var linha = Console.ReadLine()?.Trim();
    if (linha is null || linha == "sair") break;
    if (linha.Length == 0) continue;
    try
    {
        Console.WriteLine($"= {Avaliar(linha).ToString(CultureInfo.InvariantCulture)}");
    }
    catch (ArgumentException e)
    {
        Console.WriteLine($"Erro: {e.Message}");
    }
}
