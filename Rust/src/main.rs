// Calculadora de terminal em Rust.
// Uso: digite "2 + 3", "10 / 4", "2 ^ 8", "sqrt 9" ou "sair".
use std::io::{self, BufRead, Write};

fn calcular(a: f64, op: &str, b: f64) -> Result<f64, String> {
    match op {
        "+" => Ok(a + b),
        "-" => Ok(a - b),
        "*" => Ok(a * b),
        "/" if b == 0.0 => Err("divisão por zero".to_string()),
        "/" => Ok(a / b),
        "^" => Ok(a.powf(b)),
        _ => Err(format!("operador desconhecido: {op}")),
    }
}

fn raiz(a: f64) -> Result<f64, String> {
    if a < 0.0 {
        Err("raiz de número negativo".to_string())
    } else {
        Ok(a.sqrt())
    }
}

fn numero(texto: &str) -> Result<f64, String> {
    texto
        .parse::<f64>()
        .map_err(|_| format!("número inválido: {texto}"))
}

fn avaliar(linha: &str) -> Result<f64, String> {
    let partes: Vec<&str> = linha.split_whitespace().collect();
    match partes.as_slice() {
        ["sqrt", a] => raiz(numero(a)?),
        [a, op, b] => calcular(numero(a)?, op, numero(b)?),
        _ => Err("formato inválido (use: a op b  ou  sqrt a)".to_string()),
    }
}

fn main() {
    println!("Calculadora Rust — operações: + - * / ^ sqrt | 'sair' para sair");
    let stdin = io::stdin();
    let mut linhas = stdin.lock().lines();
    loop {
        print!("> ");
        io::stdout().flush().unwrap();
        let Some(Ok(entrada)) = linhas.next() else { break };
        let linha = entrada.trim();
        if linha == "sair" {
            break;
        }
        if linha.is_empty() {
            continue;
        }
        match avaliar(linha) {
            Ok(res) => println!("= {res}"),
            Err(e) => println!("Erro: {e}"),
        }
    }
}
