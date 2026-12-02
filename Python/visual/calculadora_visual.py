"""Calculadora visual em Python (Tkinter).

Executar: python calculadora_visual.py
Teclado: números, + - * / ^ .  Enter (=)  Backspace (apagar)  Esc (limpar)  r (raiz)
"""
import math
import tkinter as tk

# Cada caractere é uma tecla; ROTULOS tem o texto mostrado no botão correspondente.
TECLAS = "C<r^789/456*123-0.=+"
ROTULOS = ["C", "←", "√", "^",
           "7", "8", "9", "÷",
           "4", "5", "6", "×",
           "1", "2", "3", "−",
           "0", ".", "=", "+"]
MAX_DIGITOS = 15


class ErroCalculo(Exception):
    pass


def calcular(a: float, op: str, b: float) -> float:
    if op == "+":
        return a + b
    if op == "-":
        return a - b
    if op == "*":
        return a * b
    if op == "/":
        if b == 0:
            raise ErroCalculo("Divisão por zero")
        return a / b
    if op == "^":
        try:
            r = a ** b
        except (OverflowError, ZeroDivisionError):
            raise ErroCalculo("Resultado inválido") from None
        if isinstance(r, complex):
            raise ErroCalculo("Resultado inválido")
        return r
    raise ErroCalculo("Operador inválido")


def formatar(r: float) -> str:
    if not math.isfinite(r):
        raise ErroCalculo("Resultado inválido")
    if r == int(r) and abs(r) < 1e15:
        return str(int(r))
    return f"{r:.12g}"


def tecla_do_caractere(ch: str) -> str | None:
    if ch and ch in "0123456789+-*/^.=":
        return ch
    return {",": ".", "\r": "=", "\b": "<", "\x1b": "C",
            "c": "C", "C": "C", "r": "r", "R": "r"}.get(ch)


class Calculadora:
    """Estado e regras da calculadora, sem nada de interface."""

    def __init__(self) -> None:
        self.limpar()

    def limpar(self) -> None:
        self.visor = "0"
        self.acumulado = 0.0
        self.operador: str | None = None
        self.substituir = True  # o próximo dígito substitui o visor
        self.pronto = False     # o visor contém um segundo operando digitado
        self.erro = False

    def pressionar(self, tecla: str) -> None:
        if tecla == "C":
            self.limpar()
            return
        eh_digito = tecla in "0123456789."
        if self.erro:
            if not eh_digito:
                return
            self.limpar()
        try:
            if eh_digito:
                self._digito(tecla)
            elif tecla == "<":
                self._apagar()
            elif tecla == "r":
                self._raiz()
            elif tecla == "=":
                self._igual()
            else:
                self._operacao(tecla)
        except ErroCalculo as e:
            self.visor = str(e)
            self.erro = True

    def _digito(self, d: str) -> None:
        if self.substituir:
            self.visor = "0." if d == "." else d
            self.substituir = False
        elif d == ".":
            if "." not in self.visor:
                self.visor += "."
        elif self.visor == "0":
            self.visor = d
        elif len(self.visor) < MAX_DIGITOS:
            self.visor += d
        self.pronto = True

    def _apagar(self) -> None:
        if self.substituir:
            return
        self.visor = self.visor[:-1]
        if self.visor in ("", "-"):
            self.visor = "0"

    def _mostrar(self, r: float) -> None:
        self.visor = formatar(r)
        self.substituir = True

    def _raiz(self) -> None:
        v = float(self.visor)
        if v < 0:
            raise ErroCalculo("Raiz de negativo")
        self._mostrar(math.sqrt(v))
        self.pronto = True

    def _operacao(self, op: str) -> None:
        if self.operador and self.pronto:
            r = calcular(self.acumulado, self.operador, float(self.visor))
            self._mostrar(r)
            self.acumulado = r
        elif not self.operador:
            self.acumulado = float(self.visor)
        self.operador = op
        self.substituir = True
        self.pronto = False

    def _igual(self) -> None:
        if not self.operador:
            return
        r = calcular(self.acumulado, self.operador, float(self.visor))
        self.operador = None
        self.pronto = False
        self._mostrar(r)


class Janela:
    def __init__(self, raiz: tk.Tk) -> None:
        self.calc = Calculadora()
        raiz.title("Calculadora Python")
        raiz.resizable(False, False)
        raiz.configure(bg="#202020", padx=8, pady=8)

        self.texto = tk.StringVar(value="0")
        tk.Label(raiz, textvariable=self.texto, anchor="e", font=("Segoe UI", 28),
                 bg="#202020", fg="white", width=13, padx=8, pady=8
                 ).grid(row=0, column=0, columnspan=4, sticky="ew")

        for i, (tecla, rotulo) in enumerate(zip(TECLAS, ROTULOS)):
            if tecla == "=":
                cor = "#ff9500"
            elif tecla in "0123456789.":
                cor = "#3a3a3a"
            else:
                cor = "#505050"
            tk.Button(raiz, text=rotulo, font=("Segoe UI", 18), width=4, bg=cor, fg="white",
                      activebackground="#707070", activeforeground="white", relief="flat",
                      takefocus=0, command=lambda t=tecla: self.apertar(t)
                      ).grid(row=1 + i // 4, column=i % 4, padx=3, pady=3, ipady=6, sticky="nsew")

        raiz.bind("<Key>", self.teclado)

    def apertar(self, tecla: str) -> None:
        self.calc.pressionar(tecla)
        self.texto.set(self.calc.visor)

    def teclado(self, evento: tk.Event) -> None:
        tecla = "=" if evento.keysym == "KP_Enter" else tecla_do_caractere(evento.char)
        if tecla:
            self.apertar(tecla)


if __name__ == "__main__":
    raiz = tk.Tk()
    Janela(raiz)
    raiz.mainloop()
