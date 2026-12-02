# Calculadora visual em Ruby (LibUI).
# Instalar a biblioteca (uma vez): gem install libui
# Executar: ruby calculadora_visual.rb
require 'libui'

UI = LibUI

# Cada caractere é uma tecla; ROTULOS tem o texto mostrado no botão correspondente.
TECLAS = 'C<r^789/456*123-0.=+'
ROTULOS = %w[C ← √ ^
             7 8 9 ÷
             4 5 6 ×
             1 2 3 −
             0 . = +].freeze
MAX_DIGITOS = 15

class ErroCalculo < StandardError; end

def calcular(a, op, b)
  case op
  when '+' then a + b
  when '-' then a - b
  when '*' then a * b
  when '/'
    raise ErroCalculo, 'Divisão por zero' if b.zero?

    a / b
  when '^'
    r = a**b
    raise ErroCalculo, 'Resultado inválido' if r.is_a?(Complex) # ex.: (-8) ^ 0.5

    r
  else raise ErroCalculo, 'Operador inválido'
  end
end

def formatar(r)
  raise ErroCalculo, 'Resultado inválido' unless r.finite?
  return r.to_i.to_s if r == r.truncate && r.abs < 1e15

  format('%.12g', r)
end

# Estado e regras da calculadora, sem nada de interface.
class Calculadora
  attr_reader :visor

  def initialize
    limpar
  end

  def limpar
    @visor = '0'
    @acumulado = 0.0
    @operador = nil
    @substituir = true # o próximo dígito substitui o visor
    @pronto = false    # o visor contém um segundo operando digitado
    @erro = false
  end

  def pressionar(tecla)
    return limpar if tecla == 'C'

    eh_digito = '0123456789.'.include?(tecla)
    if @erro
      return unless eh_digito

      limpar
    end

    if eh_digito then digito(tecla)
    elsif tecla == '<' then apagar
    elsif tecla == 'r' then raiz
    elsif tecla == '=' then igual
    else operacao(tecla)
    end
  rescue ErroCalculo => e
    @visor = e.message
    @erro = true
  end

  private

  def numero = @visor.to_f

  def digito(d)
    if @substituir
      @visor = d == '.' ? '0.' : d.dup
      @substituir = false
    elsif d == '.'
      @visor += '.' unless @visor.include?('.')
    elsif @visor == '0'
      @visor = d.dup
    elsif @visor.length < MAX_DIGITOS
      @visor += d
    end
    @pronto = true
  end

  def apagar
    return if @substituir

    @visor = @visor[0...-1]
    @visor = '0' if @visor.empty? || @visor == '-'
  end

  def mostrar(r)
    @visor = formatar(r)
    @substituir = true
  end

  def raiz
    v = numero
    raise ErroCalculo, 'Raiz de negativo' if v.negative?

    mostrar(Math.sqrt(v))
    @pronto = true
  end

  def operacao(op)
    if @operador && @pronto
      r = calcular(@acumulado, @operador, numero)
      mostrar(r)
      @acumulado = r
    elsif @operador.nil?
      @acumulado = numero
    end
    @operador = op
    @substituir = true
    @pronto = false
  end

  def igual
    return unless @operador

    r = calcular(@acumulado, @operador, numero)
    @operador = nil
    @pronto = false
    mostrar(r)
  end
end

# ---------- Interface ----------

calc = Calculadora.new
UI.init

# Fonte e cor de fundo do visor
FAMILIA_FONTE = 'Segoe UI'
fonte = UI::FFI::FontDescriptor.malloc(Fiddle::RUBY_FREE)
fonte.Family = FAMILIA_FONTE
fonte.Size = 26
fonte.Weight = 400
fonte.Italic = 0
fonte.Stretch = 4

branco = UI::FFI::DrawBrush.malloc(Fiddle::RUBY_FREE)
branco.Type = 0 # cor sólida
branco.R = branco.G = branco.B = branco.A = 1.0

# O visor é uma "área" onde desenhamos o texto, para poder usar uma fonte grande.
desenhar = Fiddle::Closure::BlockCaller.new(Fiddle::TYPE_VOID, [Fiddle::TYPE_VOIDP] * 3) do |_, _, ponteiro|
  params = UI::FFI::AreaDrawParams.new(ponteiro)

  fundo = UI.draw_new_path(0)
  UI.draw_path_add_rectangle(fundo, 0, 0, params.AreaWidth, params.AreaHeight)
  UI.draw_path_end(fundo)
  UI.draw_fill(params.Context, fundo, branco)
  UI.draw_free_path(fundo)

  texto = UI.new_attributed_string(calc.visor)
  layout_params = UI::FFI::DrawTextLayoutParams.malloc(Fiddle::RUBY_FREE)
  layout_params.String = texto
  layout_params.DefaultFont = fonte
  layout_params.Width = params.AreaWidth - 16
  layout_params.Align = UI::DrawTextAlignRight
  layout = UI.draw_new_text_layout(layout_params)

  largura = Fiddle::Pointer.malloc(Fiddle::SIZEOF_DOUBLE, Fiddle::RUBY_FREE)
  altura = Fiddle::Pointer.malloc(Fiddle::SIZEOF_DOUBLE, Fiddle::RUBY_FREE)
  UI.draw_text_layout_extents(layout, largura, altura)
  y = (params.AreaHeight - altura[0, Fiddle::SIZEOF_DOUBLE].unpack1('d')) / 2

  UI.draw_text(params.Context, layout, 8, y)
  UI.draw_free_text_layout(layout)
  UI.free_attributed_string(texto)
end
ignorar = Fiddle::Closure::BlockCaller.new(Fiddle::TYPE_VOID, [Fiddle::TYPE_VOIDP]) {}
ignorar_tecla = Fiddle::Closure::BlockCaller.new(Fiddle::TYPE_INT, [Fiddle::TYPE_VOIDP]) { 0 }

eventos_visor = UI::FFI::AreaHandler.malloc(Fiddle::RUBY_FREE)
eventos_visor.Draw = desenhar
eventos_visor.MouseEvent = ignorar
eventos_visor.MouseCrossed = ignorar
eventos_visor.DragBroken = ignorar
eventos_visor.KeyEvent = ignorar_tecla
visor = UI.new_area(eventos_visor)

grade = UI.new_grid
UI.grid_set_padded(grade, 1)
UI.grid_append(grade, visor, 0, 0, 4, 1, 1, UI::AlignFill, 1, UI::AlignFill)

TECLAS.each_char.with_index do |tecla, i|
  botao = UI.new_button(ROTULOS[i])
  UI.button_on_clicked(botao) do
    calc.pressionar(tecla)
    UI.area_queue_redraw_all(visor)
  end
  UI.grid_append(grade, botao, i % 4, 1 + (i / 4), 1, 1, 1, UI::AlignFill, 1, UI::AlignFill)
end

janela = UI.new_window('Calculadora Ruby', 320, 420, 0)
UI.window_set_margined(janela, 1)
UI.window_set_resizeable(janela, 0)
UI.window_set_child(janela, grade)
UI.window_on_closing(janela) do
  UI.quit
  1
end

UI.control_show(janela)
UI.main
UI.uninit
