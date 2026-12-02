// Calculadora de terminal em TypeScript (Node.js).
// Uso: digite "2 + 3", "10 / 4", "2 ^ 8", "sqrt 9" ou "sair".
import * as readline from "node:readline";

type Operador = "+" | "-" | "*" | "/" | "^";

function calcular(a: number, op: Operador, b: number): number {
  switch (op) {
    case "+": return a + b;
    case "-": return a - b;
    case "*": return a * b;
    case "/":
      if (b === 0) throw new Error("divisão por zero");
      return a / b;
    case "^": return a ** b;
  }
}

function ehOperador(op: string): op is Operador {
  return ["+", "-", "*", "/", "^"].includes(op);
}

function raiz(a: number): number {
  if (a < 0) throw new Error("raiz de número negativo");
  return Math.sqrt(a);
}

function numero(texto: string): number {
  const n = Number(texto);
  if (texto === "" || Number.isNaN(n)) throw new Error(`número inválido: ${texto}`);
  return n;
}

function avaliar(linha: string): number {
  const partes = linha.split(/\s+/);
  if (partes.length === 2 && partes[0] === "sqrt") return raiz(numero(partes[1]));
  if (partes.length === 3) {
    const [a, op, b] = partes;
    if (!ehOperador(op)) throw new Error(`operador desconhecido: ${op}`);
    return calcular(numero(a), op, numero(b));
  }
  throw new Error("formato inválido (use: a op b  ou  sqrt a)");
}

const rl = readline.createInterface({ input: process.stdin, output: process.stdout, prompt: "> " });
console.log("Calculadora TypeScript — operações: + - * / ^ sqrt | 'sair' para sair");
rl.prompt();
rl.on("line", (entrada: string) => {
  const linha = entrada.trim();
  if (linha === "sair") {
    rl.close();
    return;
  }
  if (linha) {
    try {
      console.log(`= ${avaliar(linha)}`);
    } catch (e) {
      console.log(`Erro: ${(e as Error).message}`);
    }
  }
  rl.prompt();
});
