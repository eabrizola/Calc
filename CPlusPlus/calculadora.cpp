// Calculadora de terminal em C++.
// Uso: digite "2 + 3", "10 / 4", "2 ^ 8", "sqrt 9" ou "sair".
// Compilar: g++ -std=c++17 calculadora.cpp -o calculadora
#include <cmath>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

double calcular(double a, const std::string& op, double b) {
    if (op == "+") return a + b;
    if (op == "-") return a - b;
    if (op == "*") return a * b;
    if (op == "/") {
        if (b == 0) throw std::invalid_argument("divisão por zero");
        return a / b;
    }
    if (op == "^") return std::pow(a, b);
    throw std::invalid_argument("operador desconhecido: " + op);
}

double raiz(double a) {
    if (a < 0) throw std::invalid_argument("raiz de número negativo");
    return std::sqrt(a);
}

double numero(const std::string& texto) {
    try {
        std::size_t pos = 0;
        double n = std::stod(texto, &pos);
        if (pos == texto.size()) return n;
    } catch (const std::exception&) {
    }
    throw std::invalid_argument("número inválido: " + texto);
}

double avaliar(const std::string& linha) {
    std::istringstream in(linha);
    std::vector<std::string> partes;
    for (std::string p; in >> p;) partes.push_back(p);

    if (partes.size() == 2 && partes[0] == "sqrt") return raiz(numero(partes[1]));
    if (partes.size() == 3) return calcular(numero(partes[0]), partes[1], numero(partes[2]));
    throw std::invalid_argument("formato inválido (use: a op b  ou  sqrt a)");
}

int main() {
    std::cout << "Calculadora C++ — operações: + - * / ^ sqrt | 'sair' para sair\n";
    std::string linha;
    while (true) {
        std::cout << "> " << std::flush;
        if (!std::getline(std::cin, linha)) break;
        if (linha == "sair") break;
        if (linha.find_first_not_of(" \t\r") == std::string::npos) continue;
        try {
            double resultado = avaliar(linha);
            std::cout << "= " << resultado << "\n";
        } catch (const std::invalid_argument& e) {
            std::cout << "Erro: " << e.what() << "\n";
        }
    }
    return 0;
}
