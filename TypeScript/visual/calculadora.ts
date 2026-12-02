// Calculadora visual em TypeScript (navegador).
// Compilar: npx -p typescript tsc   (gera calculadora.js)
// Abrir: dê dois cliques em index.html.
// Teclado: números, + - * / ^ .  Enter (=)  Backspace (apagar)  Esc (limpar)  r (raiz)

type Operador = "+" | "-" | "*" | "/" | "^";

// Cada caractere é uma tecla; ROTULOS tem o texto mostrado no botão correspondente.
const TECLAS = "C<r^789/456*123-0.=+";
const ROTULOS: readonly string[] = ["C", "←", "√", "^",
                                    "7", "8", "9", "÷",
                                    "4", "5", "6", "×",
                                    "1", "2", "3", "−",
                                    "0", ".", "=", "+"];
const MAX_DIGITOS = 15;

class ErroCalculo extends Error {}

function calcular(a: number, op: Operador, b: number): number {
  switch (op) {
    case "+": return a + b;
    case "-": return a - b;
    case "*": return a * b;
    case "/":
      if (b === 0) throw new ErroCalculo("Divisão por zero");
      return a / b;
    case "^": return a ** b;
  }
}

function formatar(r: number): string {
  if (!Number.isFinite(r)) throw new ErroCalculo("Resultado inválido");
  if (Number.isInteger(r) && Math.abs(r) < 1e15) return String(r === 0 ? 0 : r);
  return String(Number(r.toPrecision(12)));
}

const ehDigito = (t: string): boolean => "0123456789.".includes(t);
const ehOperador = (t: string): t is Operador => "+-*/^".includes(t);

// Estado e regras da calculadora, sem nada de interface.
class Calculadora {
  visor = "0";
  private acumulado = 0;
  private operador: Operador | null = null;
  private substituir = true; // o próximo dígito substitui o visor
  private pronto = false;    // o visor contém um segundo operando digitado
  private erro = false;

  limpar(): void {
    this.visor = "0";
    this.acumulado = 0;
    this.operador = null;
    this.substituir = true;
    this.pronto = false;
    this.erro = false;
  }

  pressionar(tecla: string): void {
    if (tecla === "C") return this.limpar();
    if (this.erro) {
      if (!ehDigito(tecla)) return;
      this.limpar();
    }
    try {
      if (ehDigito(tecla)) this.digito(tecla);
      else if (tecla === "<") this.apagar();
      else if (tecla === "r") this.raiz();
      else if (tecla === "=") this.igual();
      else if (ehOperador(tecla)) this.operacao(tecla);
    } catch (e) {
      if (!(e instanceof ErroCalculo)) throw e;
      this.visor = e.message;
      this.erro = true;
    }
  }

  private digito(d: string): void {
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

  private apagar(): void {
    if (this.substituir) return;
    this.visor = this.visor.slice(0, -1);
    if (this.visor === "" || this.visor === "-") this.visor = "0";
  }

  private mostrar(r: number): void {
    this.visor = formatar(r);
    this.substituir = true;
  }

  private raiz(): void {
    const v = Number(this.visor);
    if (v < 0) throw new ErroCalculo("Raiz de negativo");
    this.mostrar(Math.sqrt(v));
    this.pronto = true;
  }

  private operacao(op: Operador): void {
    if (this.operador && this.pronto) {
      const r = calcular(this.acumulado, this.operador, Number(this.visor));
      this.mostrar(r);
      this.acumulado = r;
    } else if (!this.operador) {
      this.acumulado = Number(this.visor);
    }
    this.operador = op;
    this.substituir = true;
    this.pronto = false;
  }

  private igual(): void {
    if (!this.operador) return;
    const r = calcular(this.acumulado, this.operador, Number(this.visor));
    this.operador = null;
    this.pronto = false;
    this.mostrar(r);
  }
}

function teclaDoTeclado(chave: string): string | null {
  const especiais: Record<string, string> = {
    Enter: "=", Backspace: "<", Escape: "C", Delete: "C", ",": ".", c: "C", r: "r", R: "r",
  };
  if (chave in especiais) return especiais[chave];
  if (chave.length === 1 && "0123456789+-*/^.=C".includes(chave)) return chave;
  return null;
}

function iniciar(): void {
  const calc = new Calculadora();
  const visor = document.getElementById("visor") as HTMLOutputElement;
  const teclado = document.getElementById("teclado") as HTMLDivElement;

  const apertar = (tecla: string): void => {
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

  document.addEventListener("keydown", (evento: KeyboardEvent) => {
    const tecla = teclaDoTeclado(evento.key);
    if (tecla) {
      evento.preventDefault();
      apertar(tecla);
    }
  });
}

if (typeof document !== "undefined") iniciar();
