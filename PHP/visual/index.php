<?php
// Calculadora visual em PHP. O cálculo acontece no servidor: cada botão envia
// um formulário, e o estado da calculadora viaja em campos ocultos.
//
// Executar (dentro desta pasta): php -S localhost:8000
// Depois abra http://localhost:8000 no navegador.

const TECLAS = 'C<r^789/456*123-0.=+';
const ROTULOS = ['C', '←', '√', '^',
                 '7', '8', '9', '÷',
                 '4', '5', '6', '×',
                 '1', '2', '3', '−',
                 '0', '.', '=', '+'];
const MAX_DIGITOS = 15;

class ErroCalculo extends Exception {}

function calcular(float $a, string $op, float $b): float
{
    return match ($op) {
        '+' => $a + $b,
        '-' => $a - $b,
        '*' => $a * $b,
        '/' => $b == 0 ? throw new ErroCalculo('Divisão por zero') : $a / $b,
        '^' => $a ** $b,
        default => throw new ErroCalculo('Operador inválido'),
    };
}

function formatar(float $r): string
{
    if (!is_finite($r)) {
        throw new ErroCalculo('Resultado inválido');
    }
    if ($r == floor($r) && abs($r) < 1e15) {
        return sprintf('%.0f', $r == 0 ? 0 : $r);
    }
    return sprintf('%.12g', $r);
}

function ehDigito(string $t): bool
{
    return $t !== '' && str_contains('0123456789.', $t);
}

// Estado e regras da calculadora, sem nada de interface.
class Calculadora
{
    public string $visor = '0';
    public float $acumulado = 0;
    public string $operador = '';   // '' = nenhum
    public bool $substituir = true; // o próximo dígito substitui o visor
    public bool $pronto = false;    // o visor contém um segundo operando digitado
    public bool $erro = false;

    public static function doFormulario(array $dados): self
    {
        $c = new self();
        if (isset($dados['visor'])) {
            $c->visor = (string) $dados['visor'];
            $c->acumulado = (float) ($dados['acumulado'] ?? 0);
            $c->operador = str_contains('+-*/^', $dados['operador'] ?? '') ? ($dados['operador'] ?? '') : '';
            $c->substituir = ($dados['substituir'] ?? '1') === '1';
            $c->pronto = ($dados['pronto'] ?? '0') === '1';
            $c->erro = ($dados['erro'] ?? '0') === '1';
            if (!$c->erro && !is_numeric($c->visor)) {
                $c->limpar();
            }
        }
        return $c;
    }

    public function limpar(): void
    {
        $this->visor = '0';
        $this->acumulado = 0;
        $this->operador = '';
        $this->substituir = true;
        $this->pronto = false;
        $this->erro = false;
    }

    public function pressionar(string $tecla): void
    {
        if ($tecla === 'C') {
            $this->limpar();
            return;
        }
        if ($this->erro) {
            if (!ehDigito($tecla)) {
                return;
            }
            $this->limpar();
        }
        try {
            match (true) {
                ehDigito($tecla) => $this->digito($tecla),
                $tecla === '<' => $this->apagar(),
                $tecla === 'r' => $this->raiz(),
                $tecla === '=' => $this->igual(),
                str_contains('+-*/^', $tecla) => $this->operacao($tecla),
                default => null,
            };
        } catch (ErroCalculo $e) {
            $this->visor = $e->getMessage();
            $this->erro = true;
        }
    }

    private function digito(string $d): void
    {
        if ($this->substituir) {
            $this->visor = $d === '.' ? '0.' : $d;
            $this->substituir = false;
        } elseif ($d === '.') {
            if (!str_contains($this->visor, '.')) {
                $this->visor .= '.';
            }
        } elseif ($this->visor === '0') {
            $this->visor = $d;
        } elseif (strlen($this->visor) < MAX_DIGITOS) {
            $this->visor .= $d;
        }
        $this->pronto = true;
    }

    private function apagar(): void
    {
        if ($this->substituir) {
            return;
        }
        $this->visor = substr($this->visor, 0, -1);
        if ($this->visor === '' || $this->visor === '-') {
            $this->visor = '0';
        }
    }

    private function mostrar(float $r): void
    {
        $this->visor = formatar($r);
        $this->substituir = true;
    }

    private function raiz(): void
    {
        $v = (float) $this->visor;
        if ($v < 0) {
            throw new ErroCalculo('Raiz de negativo');
        }
        $this->mostrar(sqrt($v));
        $this->pronto = true;
    }

    private function operacao(string $op): void
    {
        if ($this->operador !== '' && $this->pronto) {
            $r = calcular($this->acumulado, $this->operador, (float) $this->visor);
            $this->mostrar($r);
            $this->acumulado = $r;
        } elseif ($this->operador === '') {
            $this->acumulado = (float) $this->visor;
        }
        $this->operador = $op;
        $this->substituir = true;
        $this->pronto = false;
    }

    private function igual(): void
    {
        if ($this->operador === '') {
            return;
        }
        $r = calcular($this->acumulado, $this->operador, (float) $this->visor);
        $this->operador = '';
        $this->pronto = false;
        $this->mostrar($r);
    }
}

$calc = Calculadora::doFormulario($_POST);
if (isset($_POST['tecla'])) {
    $calc->pressionar((string) $_POST['tecla']);
}

function h(string $s): string
{
    return htmlspecialchars($s, ENT_QUOTES, 'UTF-8');
}
?>
<!doctype html>
<html lang="pt-BR">
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>Calculadora PHP</title>
  <style>
    * { box-sizing: border-box; }
    body { margin: 0; min-height: 100vh; display: grid; place-items: center; background: #111;
           font-family: "Segoe UI", system-ui, sans-serif; }
    form { width: 320px; padding: 16px; border-radius: 16px; background: #202020;
           box-shadow: 0 10px 30px rgb(0 0 0 / 0.5); }
    h1 { margin: 0 0 8px; font-size: 14px; font-weight: 400; color: #999; }
    output { display: block; height: 72px; padding: 8px 4px; overflow: hidden; color: #fff;
             font-size: 36px; text-align: right; white-space: nowrap; }
    .teclado { display: grid; grid-template-columns: repeat(4, 1fr); gap: 8px; }
    button { height: 60px; border: none; border-radius: 10px; background: #505050; color: #fff;
             font-size: 22px; cursor: pointer; }
    button.numero { background: #3a3a3a; }
    button.igual { background: #777bb3; }
    button:hover { filter: brightness(1.25); }
  </style>
</head>
<body>
  <form method="post">
    <h1>Calculadora PHP</h1>
    <output><?= h($calc->visor) ?></output>
    <input type="hidden" name="visor" value="<?= h($calc->visor) ?>">
    <input type="hidden" name="acumulado" value="<?= h((string) $calc->acumulado) ?>">
    <input type="hidden" name="operador" value="<?= h($calc->operador) ?>">
    <input type="hidden" name="substituir" value="<?= $calc->substituir ? '1' : '0' ?>">
    <input type="hidden" name="pronto" value="<?= $calc->pronto ? '1' : '0' ?>">
    <input type="hidden" name="erro" value="<?= $calc->erro ? '1' : '0' ?>">
    <div class="teclado">
      <?php foreach (str_split(TECLAS) as $i => $tecla): ?>
        <?php $classe = ehDigito($tecla) ? 'numero' : ($tecla === '=' ? 'igual' : ''); ?>
        <button name="tecla" value="<?= h($tecla) ?>" class="<?= $classe ?>"><?= ROTULOS[$i] ?></button>
      <?php endforeach; ?>
    </div>
  </form>
  <script>
    // Atalhos de teclado: cada tecla "clica" no botão correspondente.
    const especiais = { Enter: "=", Backspace: "<", Escape: "C", Delete: "C", ",": ".", c: "C", r: "r", R: "r" };
    document.addEventListener("keydown", (e) => {
      const tecla = especiais[e.key] ?? (e.key.length === 1 && "0123456789+-*/^.=C".includes(e.key) ? e.key : null);
      const botao = tecla && document.querySelector(`button[value="${CSS.escape(tecla)}"]`);
      if (botao) { e.preventDefault(); botao.click(); }
    });
  </script>
</body>
</html>
