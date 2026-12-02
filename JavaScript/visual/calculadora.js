// Calculadora visual em JavaScript (navegador).
// Abrir: dê dois cliques em index.html.
// Teclado: números, + - * / ^ .  Enter (=)  Backspace (apagar)  Esc (limpar)  r (raiz)

// Cada caractere é uma tecla; ROTULOS tem o texto mostrado no botão correspondente.
const TECLAS = "C<r^789/456*123-0.=+";
const ROTULOS = ["C", "←", "√", "^",
                 "7", "8", "9", "÷",
                 "4", "5", "6", "×",
                 "1", "2", "3", "−",
                 "0", ".", "=", "+"];
const MAX_DIGITOS = 15;

class ErroCalculo extends Error {}

function calcular(a, op, b) {
  switch (op) {
    case "+": return a + b;
    case "-": return a - b;
    case "*": return a * b;
    case "/":
      if (b === 0) throw new ErroCalculo("Divisão por zero");
      return a / b;
    case "^": return a ** b;
  }
  throw new ErroCalculo("Operador inválido");
}

function formatar(r) {
  if (!Number.isFinite(r)) throw new ErroCalculo("Resultado inválido");
  if (Number.isInteger(r) && Math.abs(r) < 1e15) return String(r === 0 ? 0 : r);
  return String(Number(r.toPrecision(12)));
}

const ehDigito = (t) => "0123456789.".includes(t);

// Estado e regras da calculadora, sem nada de interface.
class Calculadora {
  constructor() {
    this.limpar();
  }

  limpar() {
    this.visor = "0";
    this.acumulado = 0;
    this.operador = null;
    this.substituir = true; // o próximo dígito substitui o visor
    this.pronto = false;    // o visor contém um segundo operando digitado
    this.erro = false;
  }

  pressionar(tecla) {
    if (tecla === "C") return this.limpar();
    if (this.erro) {
      if (!ehDigito(tecla)) return;
      this.limpar();
    }
    try {
      if (ehDigito(tecla)) this.#digito(tecla);
      else if (tecla === "<") this.#apagar();
      else if (tecla === "r") this.#raiz();
      else if (tecla === "=") this.#igual();
      else this.#operacao(tecla);
    } catch (e) {
      if (!(e instanceof ErroCalculo)) throw e;
      this.visor = e.message;
      this.erro = true;
    }
  }

  #digito(d) {
    if (this.substituir) {
      this.visor = d === "." ? "0." : d;
      this.substituir = false;
    } else if (d === ".") {
      if (!this.visor.includes(".")) this.visor += ".";
    } else if (this.visor === "0") {
      this.visor = d;
    } else if (this.visor.length < MAX_DIGITOS) {
      this.visor += d;
    }
    this.pronto = true;
  }

  #apagar() {
    if (this.substituir) return;
    this.visor = this.visor.slice(0, -1);
    if (this.visor === "" || this.visor === "-") this.visor = "0";
  }

  #mostrar(r) {
    this.visor = formatar(r);
    this.substituir = true;
  }

  #raiz() {
    const v = Number(this.visor);
    if (v < 0) throw new ErroCalculo("Raiz de negativo");
    this.#mostrar(Math.sqrt(v));
    this.pronto = true;
  }

  #operacao(op) {
    if (this.operador && this.pronto) {
      const r = calcular(this.acumulado, this.operador, Number(this.visor));
      this.#mostrar(r);
      this.acumulado = r;
    } else if (!this.operador) {
      this.acumulado = Number(this.visor);
    }
    this.operador = op;
    this.substituir = true;
    this.pronto = false;
  }

  #igual() {
    if (!this.operador) return;
    const r = calcular(this.acumulado, this.operador, Number(this.visor));
    this.operador = null;
    this.pronto = false;
    this.#mostrar(r);
  }
}

function teclaDoTeclado(chave) {
  const especiais = { Enter: "=", Backspace: "<", Escape: "C", Delete: "C", ",": ".", c: "C", r: "r", R: "r" };
  if (chave in especiais) return especiais[chave];
  if (chave.length === 1 && "0123456789+-*/^.=C".includes(chave)) return chave;
  return null;
}

function iniciar() {
  const calc = new Calculadora();
  const visor = document.getElementById("visor");
  const teclado = document.getElementById("teclado");

  const apertar = (tecla) => {
    calc.pressionar(tecla);
    visor.textContent = calc.visor;
  };

  [...TECLAS].forEach((tecla, i) => {
    const botao = document.createElement("button");
    botao.textContent = ROTULOS[i];
    if (ehDigito(tecla)) botao.classList.add("numero");
    if (tecla === "=") botao.classList.add("igual");
    botao.addEventListener("click", () => {
      apertar(tecla);
      botao.blur(); // evita que Enter "clique" de novo no último botão
    });
    teclado.append(botao);
  });

  document.addEventListener("keydown", (evento) => {
    const tecla = teclaDoTeclado(evento.key);
    if (tecla) {
      evento.preventDefault();
      apertar(tecla);
    }
  });
}

if (typeof document !== "undefined") iniciar();
