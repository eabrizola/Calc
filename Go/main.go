// Calculadora de terminal em Go.
// Uso: digite "2 + 3", "10 / 4", "2 ^ 8", "sqrt 9" ou "sair".
package main

import (
	"bufio"
	"errors"
	"fmt"
	"math"
	"os"
	"strconv"
	"strings"
)

func calcular(a float64, op string, b float64) (float64, error) {
	switch op {
	case "+":
		return a + b, nil
	case "-":
		return a - b, nil
	case "*":
		return a * b, nil
	case "/":
		if b == 0 {
			return 0, errors.New("divisão por zero")
		}
		return a / b, nil
	case "^":
		return math.Pow(a, b), nil
	}
	return 0, fmt.Errorf("operador desconhecido: %s", op)
}

func raiz(a float64) (float64, error) {
	if a < 0 {
		return 0, errors.New("raiz de número negativo")
	}
	return math.Sqrt(a), nil
}

func numero(texto string) (float64, error) {
	n, err := strconv.ParseFloat(texto, 64)
	if err != nil {
		return 0, fmt.Errorf("número inválido: %s", texto)
	}
	return n, nil
}

func avaliar(linha string) (float64, error) {
	partes := strings.Fields(linha)
	if len(partes) == 2 && partes[0] == "sqrt" {
		a, err := numero(partes[1])
		if err != nil {
			return 0, err
		}
		return raiz(a)
	}
	if len(partes) == 3 {
		a, err := numero(partes[0])
		if err != nil {
			return 0, err
		}
		b, err := numero(partes[2])
		if err != nil {
			return 0, err
		}
		return calcular(a, partes[1], b)
	}
	return 0, errors.New("formato inválido (use: a op b  ou  sqrt a)")
}

func main() {
	fmt.Println("Calculadora Go — operações: + - * / ^ sqrt | 'sair' para sair")
	scanner := bufio.NewScanner(os.Stdin)
	for {
		fmt.Print("> ")
		if !scanner.Scan() {
			break
		}
		linha := strings.TrimSpace(scanner.Text())
		if linha == "sair" {
			break
		}
		if linha == "" {
			continue
		}
		if res, err := avaliar(linha); err != nil {
			fmt.Println("Erro:", err)
		} else {
			fmt.Println("=", res)
		}
	}
}
