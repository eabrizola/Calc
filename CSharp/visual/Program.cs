// Calculadora visual em C# (Windows Forms).
// Executar: dotnet run
// Teclado: números, + - * / ^ .  Enter (=)  Backspace (apagar)  Esc (limpar)  r (raiz)
using System.Globalization;

namespace CalculadoraVisual;

static class Program
{
    [STAThread]
    static void Main()
    {
        ApplicationConfiguration.Initialize();
        Application.Run(new Janela());
    }
}

class ErroCalculo(string mensagem) : Exception(mensagem);

/// <summary>Estado e regras da calculadora, sem nada de interface.</summary>
class Calculadora
{
    const int MaxDigitos = 15;

    public string Visor { get; private set; } = "0";
    double acumulado;
    char operador;      // '\0' = nenhum
    bool substituir = true; // o próximo dígito substitui o visor
    bool pronto;        // o visor contém um segundo operando digitado
    bool erro;

    public static char TeclaDoCaractere(char ch) => ch switch
    {
        >= '0' and <= '9' or '+' or '-' or '*' or '/' or '^' or '.' or '=' => ch,
        ',' => '.',
        '\r' or '\n' => '=',
        '\b' => '<',
        '\u001b' or 'c' or 'C' => 'C',
        'r' or 'R' => 'r',
        _ => '\0',
    };

    static double Calcular(double a, char op, double b) => op switch
    {
        '+' => a + b,
        '-' => a - b,
        '*' => a * b,
        '/' => b == 0 ? throw new ErroCalculo("Divisão por zero") : a / b,
        '^' => Math.Pow(a, b),
        _ => throw new ErroCalculo("Operador inválido"),
    };

    static string Formatar(double r)
    {
        if (!double.IsFinite(r)) throw new ErroCalculo("Resultado inválido");
        if (r == Math.Floor(r) && Math.Abs(r) < 1e15) return ((long)r).ToString(CultureInfo.InvariantCulture);
        return r.ToString("G12", CultureInfo.InvariantCulture);
    }

    double Numero() => double.Parse(Visor, CultureInfo.InvariantCulture);

    public void Limpar()
    {
        Visor = "0";
        acumulado = 0;
        operador = '\0';
        substituir = true;
        pronto = false;
        erro = false;
    }

    public void Pressionar(char tecla)
    {
        if (tecla == 'C')
        {
            Limpar();
            return;
        }
        bool ehDigito = char.IsAsciiDigit(tecla) || tecla == '.';
        if (erro)
        {
            if (!ehDigito) return;
            Limpar();
        }
        try
        {
            if (ehDigito) Digito(tecla);
            else if (tecla == '<') Apagar();
            else if (tecla == 'r') Raiz();
            else if (tecla == '=') Igual();
            else Operacao(tecla);
        }
        catch (ErroCalculo e)
        {
            Visor = e.Message;
            erro = true;
        }
    }

    void Digito(char d)
    {
        if (substituir)
        {
            Visor = d == '.' ? "0." : d.ToString();
            substituir = false;
        }
        else if (d == '.')
        {
            if (!Visor.Contains('.')) Visor += ".";
        }
        else if (Visor == "0")
        {
            Visor = d.ToString();
        }
        else if (Visor.Length < MaxDigitos)
        {
            Visor += d;
        }
        pronto = true;
    }

    void Apagar()
    {
        if (substituir) return;
        Visor = Visor[..^1];
        if (Visor is "" or "-") Visor = "0";
    }

    void Mostrar(double r)
    {
        Visor = Formatar(r);
        substituir = true;
    }

    void Raiz()
    {
        double v = Numero();
        if (v < 0) throw new ErroCalculo("Raiz de negativo");
        Mostrar(Math.Sqrt(v));
        pronto = true;
    }

    void Operacao(char op)
    {
        if (operador != '\0' && pronto)
        {
            double r = Calcular(acumulado, operador, Numero());
            Mostrar(r);
            acumulado = r;
        }
        else if (operador == '\0')
        {
            acumulado = Numero();
        }
        operador = op;
        substituir = true;
        pronto = false;
    }

    void Igual()
    {
        if (operador == '\0') return;
        double r = Calcular(acumulado, operador, Numero());
        operador = '\0';
        pronto = false;
        Mostrar(r);
    }
}

/// <summary>Botão que não recebe foco, para o Enter não "clicar" nele de novo.</summary>
class BotaoSemFoco : Button
{
    public BotaoSemFoco() => SetStyle(ControlStyles.Selectable, false);
}

class Janela : Form
{
    // Cada caractere é uma tecla; Rotulos tem o texto mostrado no botão correspondente.
    const string Teclas = "C<r^789/456*123-0.=+";
    static readonly string[] Rotulos =
    [
        "C", "←", "√", "^",
        "7", "8", "9", "÷",
        "4", "5", "6", "×",
        "1", "2", "3", "−",
        "0", ".", "=", "+",
    ];

    readonly Calculadora calc = new();
    readonly Label visor;

    public Janela()
    {
        SuspendLayout();
        Text = "Calculadora C#";
        FormBorderStyle = FormBorderStyle.FixedSingle;
        MaximizeBox = false;
        StartPosition = FormStartPosition.CenterScreen;
        ClientSize = new Size(320, 426);
        KeyPreview = true;

        visor = new Label
        {
            Text = "0",
            TextAlign = ContentAlignment.MiddleRight,
            Font = new Font("Segoe UI", 26f),
            BackColor = Color.White,
            BorderStyle = BorderStyle.FixedSingle,
            Bounds = new Rectangle(10, 10, 300, 70),
        };
        Controls.Add(visor);

        var fonteBotao = new Font("Segoe UI", 15f);
        for (int i = 0; i < Teclas.Length; i++)
        {
            char tecla = Teclas[i];
            var botao = new BotaoSemFoco
            {
                Text = Rotulos[i],
                Font = fonteBotao,
                Bounds = new Rectangle(10 + i % 4 * 76, 90 + i / 4 * 66, 72, 62),
            };
            if (tecla == '=') botao.BackColor = Color.FromArgb(255, 200, 120);
            botao.Click += (_, _) => Apertar(tecla);
            Controls.Add(botao);
        }

        KeyPress += (_, e) =>
        {
            char tecla = Calculadora.TeclaDoCaractere(e.KeyChar);
            if (tecla == '\0') return;
            Apertar(tecla);
            e.Handled = true;
        };

        AutoScaleDimensions = new SizeF(96f, 96f);
        AutoScaleMode = AutoScaleMode.Dpi;
        ResumeLayout(false);
    }

    void Apertar(char tecla)
    {
        calc.Pressionar(tecla);
        visor.Text = calc.Visor;
    }
}
