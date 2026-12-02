// Calculadora de terminal em JavaScript (Node.js).
// Uso: digite "2 + 3", "10 / 4", "2 ^ 8", "sqrt 9" ou "sair".
const readline = require("node:readline");

function calcular(a, op, b) {
  switch (op) {
    case "+": return a + b;
    case "-": return a - b;
    case "*": return a * b;
    case "/":
      if (b === 0) throw new Error("divisão por zero");
      return a / b;
    case "^": return a ** b;
    default: throw new Error(`operador desconhecido: ${op}`);
  }
}

function raiz(a) {
  if (a < 0) throw new Error("raiz de número negativo");
  return Math.sqrt(a);
}

function numero(texto) {
  const n = Number(texto);
  if (texto === "" || Number.isNaN(n)) throw new Error(`número inválido: ${texto}`);
  return n;
}

function avaliar(linha) {
  const partes = linha.split(/\s+/);
  if (partes.length === 2 && partes[0] === "sqrt") return raiz(numero(partes[1]));
  if (partes.length === 3) return calcular(numero(partes[0]), partes[1], numero(partes[2]));
  throw new Error("formato inválido (use: a op b  ou  sqrt a)");
}

const rl = readline.createInterface({ input: process.stdin, output: process.stdout, prompt: "> " });
console.log("Calculadora JavaScript — operações: + - * / ^ sqrt | 'sair' para sair");
rl.prompt();
rl.on("line", (entrada) => {
  const linha = entrada.trim();
  if (linha === "sair") return rl.close();
  if (linha) {
    try {
      console.log(`= ${avaliar(linha)}`);
    } catch (e) {
      console.log(`Erro: ${e.message}`);
    }
  }
  rl.prompt();
});
