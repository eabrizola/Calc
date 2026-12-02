"""Calculadora de terminal em Python.

Uso: digite "2 + 3", "10 / 4", "2 ^ 8", "sqrt 9" ou "sair".
"""
import math


def calcular(a: float, op: str, b: float) -> float:
    if op == "+":
        return a + b
    if op == "-":
        return a - b
    if op == "*":
        return a * b
    if op == "/":
        if b == 0:
            raise ValueError("divisão por zero")
        return a / b
    if op == "^":
        return a ** b
    raise ValueError(f"operador desconhecido: {op}")


def raiz(a: float) -> float:
    if a < 0:
        raise ValueError("raiz de número negativo")
    return math.sqrt(a)


def numero(texto: str) -> float:
    try:
        return float(texto)
    except ValueError:
        raise ValueError(f"número inválido: {texto}") from None


def avaliar(linha: str) -> float:
    partes = linha.split()
    if len(partes) == 2 and partes[0] == "sqrt":
        return raiz(numero(partes[1]))
    if len(partes) == 3:
        return calcular(numero(partes[0]), partes[1], numero(partes[2]))
    raise ValueError("formato inválido (use: a op b  ou  sqrt a)")


def main() -> None:
    print("Calculadora Python — operações: + - * / ^ sqrt | 'sair' para sair")
    while True:
        try:
            linha = input("> ").strip()
        except EOFError:
            break
        if linha == "sair":
            break
        if not linha:
            continue
        try:
            print(f"= {avaliar(linha):g}")
        except ValueError as e:
            print(f"Erro: {e}")


if __name__ == "__main__":
    main()
