<?php
// Calculadora de terminal em PHP (CLI).
// Uso: digite "2 + 3", "10 / 4", "2 ^ 8", "sqrt 9" ou "sair".

function calcular(float $a, string $op, float $b): float
{
    return match ($op) {
        '+' => $a + $b,
        '-' => $a - $b,
        '*' => $a * $b,
        '/' => $b == 0 ? throw new InvalidArgumentException('divisão por zero') : $a / $b,
        '^' => $a ** $b,
        default => throw new InvalidArgumentException("operador desconhecido: $op"),
    };
}

function raiz(float $a): float
{
    if ($a < 0) {
        throw new InvalidArgumentException('raiz de número negativo');
    }
    return sqrt($a);
}

function numero(string $texto): float
{
    if (!is_numeric($texto)) {
        throw new InvalidArgumentException("número inválido: $texto");
    }
    return (float) $texto;
}

function avaliar(string $linha): float
{
    $partes = preg_split('/\s+/', $linha);
    if (count($partes) === 2 && $partes[0] === 'sqrt') {
        return raiz(numero($partes[1]));
    }
    if (count($partes) === 3) {
        return calcular(numero($partes[0]), $partes[1], numero($partes[2]));
    }
    throw new InvalidArgumentException('formato inválido (use: a op b  ou  sqrt a)');
}

echo "Calculadora PHP — operações: + - * / ^ sqrt | 'sair' para sair\n";
while (true) {
    echo '> ';
    $entrada = fgets(STDIN);
    if ($entrada === false) {
        break;
    }
    $linha = trim($entrada);
    if ($linha === 'sair') {
        break;
    }
    if ($linha === '') {
        continue;
    }
    try {
        echo '= ' . avaliar($linha) . "\n";
    } catch (InvalidArgumentException $e) {
        echo 'Erro: ' . $e->getMessage() . "\n";
    }
}
