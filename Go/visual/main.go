// Calculadora visual em Go (Fyne).
// Executar: go run .
// Gerar o .exe sem janela de console: go build -ldflags -H=windowsgui
// Teclado: números, + - * / ^ .  Enter (=)  Backspace (apagar)  Esc (limpar)  r (raiz)
package main

import (
	"errors"
	"image/color"
	"math"
	"strconv"
	"strings"

	"fyne.io/fyne/v2"
	"fyne.io/fyne/v2/app"
	"fyne.io/fyne/v2/canvas"
	"fyne.io/fyne/v2/container"
	"fyne.io/fyne/v2/widget"
)

// Cada caractere é uma tecla; rotulos tem o texto mostrado no botão correspondente.
const teclas = "C<r^789/456*123-0.=+"

var rotulos = []string{
	"C", "←", "√", "^",
	"7", "8", "9", "÷",
	"4", "5", "6", "×",
	"1", "2", "3", "−",
	"0", ".", "=", "+",
}

const maxDigitos = 15

func calcular(a float64, op byte, b float64) (float64, error) {
	switch op {
	case '+':
		return a + b, nil
	case '-':
		return a - b, nil
	case '*':
		return a * b, nil
	case '/':
		if b == 0 {
			return 0, errors.New("Divisão por zero")
		}
		return a / b, nil
	case '^':
		return math.Pow(a, b), nil
	}
	return 0, errors.New("Operador inválido")
}

func formatar(r float64) (string, error) {
	if math.IsNaN(r) || math.IsInf(r, 0) {
		return "", errors.New("Resultado inválido")
	}
	if r == math.Trunc(r) && math.Abs(r) < 1e15 {
		return strconv.FormatInt(int64(r), 10), nil
	}
	return strconv.FormatFloat(r, 'g', 12, 64), nil
}

func teclaDoCaractere(ch rune) byte {
	if strings.ContainsRune("0123456789+-*/^.=", ch) {
		return byte(ch)
	}
	switch ch {
	case ',':
		return '.'
	case 'c', 'C':
		return 'C'
	case 'r', 'R':
		return 'r'
	}
	return 0
}

// Calculadora guarda o estado e as regras, sem nada de interface.
type Calculadora struct {
	visor      string
	acumulado  float64
	operador   byte // 0 = nenhum
	substituir bool // o próximo dígito substitui o visor
	pronto     bool // o visor contém um segundo operando digitado
	erro       bool
}

func novaCalculadora() *Calculadora {
	c := &Calculadora{}
	c.limpar()
	return c
}

func (c *Calculadora) limpar() {
	*c = Calculadora{visor: "0", substituir: true}
}

func (c *Calculadora) numero() float64 {
	v, _ := strconv.ParseFloat(c.visor, 64)
	return v
}

func (c *Calculadora) pressionar(tecla byte) {
	if tecla == 'C' {
		c.limpar()
		return
	}
	ehDigito := (tecla >= '0' && tecla <= '9') || tecla == '.'
	if c.erro {
		if !ehDigito {
			return
		}
		c.limpar()
	}
	var err error
	switch {
	case ehDigito:
		c.digito(tecla)
	case tecla == '<':
		c.apagar()
	case tecla == 'r':
		err = c.raiz()
	case tecla == '=':
		err = c.igual()
	default:
		err = c.operacao(tecla)
	}
	if err != nil {
		c.visor = err.Error()
		c.erro = true
	}
}

func (c *Calculadora) digito(d byte) {
	switch {
	case c.substituir:
		if d == '.' {
			c.visor = "0."
		} else {
			c.visor = string(d)
		}
		c.substituir = false
	case d == '.':
		if !strings.Contains(c.visor, ".") {
			c.visor += "."
		}
	case c.visor == "0":
		c.visor = string(d)
	case len(c.visor) < maxDigitos:
		c.visor += string(d)
	}
	c.pronto = true
}

func (c *Calculadora) apagar() {
	if c.substituir {
		return
	}
	c.visor = c.visor[:len(c.visor)-1]
	if c.visor == "" || c.visor == "-" {
		c.visor = "0"
	}
}

func (c *Calculadora) mostrar(r float64) error {
	texto, err := formatar(r)
	if err != nil {
		return err
	}
	c.visor = texto
	c.substituir = true
	return nil
}

func (c *Calculadora) raiz() error {
	v := c.numero()
	if v < 0 {
		return errors.New("Raiz de negativo")
	}
	c.pronto = true
	return c.mostrar(math.Sqrt(v))
}

func (c *Calculadora) operacao(op byte) error {
	if c.operador != 0 && c.pronto {
		r, err := calcular(c.acumulado, c.operador, c.numero())
		if err != nil {
			return err
		}
		if err := c.mostrar(r); err != nil {
			return err
		}
		c.acumulado = r
	} else if c.operador == 0 {
		c.acumulado = c.numero()
	}
	c.operador = op
	c.substituir = true
	c.pronto = false
	return nil
}

func (c *Calculadora) igual() error {
	if c.operador == 0 {
		return nil
	}
	r, err := calcular(c.acumulado, c.operador, c.numero())
	c.operador = 0
	c.pronto = false
	if err != nil {
		return err
	}
	return c.mostrar(r)
}

func main() {
	calc := novaCalculadora()

	a := app.New()
	janela := a.NewWindow("Calculadora Go")

	visor := canvas.NewText("0", color.White)
	visor.TextSize = 32
	visor.Alignment = fyne.TextAlignTrailing
	fundo := canvas.NewRectangle(color.NRGBA{R: 0x20, G: 0x20, B: 0x20, A: 0xff})
	topo := container.NewStack(fundo, container.NewPadded(visor))

	apertar := func(tecla byte) {
		calc.pressionar(tecla)
		visor.Text = calc.visor
		visor.Refresh()
	}

	grade := container.NewGridWithColumns(4)
	for i := 0; i < len(teclas); i++ {
		tecla := teclas[i]
		botao := widget.NewButton(rotulos[i], func() { apertar(tecla) })
		if tecla == '=' {
			botao.Importance = widget.HighImportance
		}
		grade.Add(botao)
	}

	janela.Canvas().SetOnTypedRune(func(ch rune) {
		if tecla := teclaDoCaractere(ch); tecla != 0 {
			apertar(tecla)
		}
	})
	janela.Canvas().SetOnTypedKey(func(k *fyne.KeyEvent) {
		switch k.Name {
		case fyne.KeyReturn, fyne.KeyEnter:
			apertar('=')
		case fyne.KeyBackspace:
			apertar('<')
		case fyne.KeyEscape:
			apertar('C')
		}
	})

	janela.SetContent(container.NewBorder(topo, nil, nil, nil, grade))
	janela.Resize(fyne.NewSize(320, 440))
	janela.SetFixedSize(true)
	janela.ShowAndRun()
}
