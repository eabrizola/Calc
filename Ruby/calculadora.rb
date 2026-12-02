# Calculadora de terminal em Ruby.
# Uso: digite "2 + 3", "10 / 4", "2 ^ 8", "sqrt 9" ou "sair".

def calcular(a, op, b)
  case op
  when "+" then a + b
  when "-" then a - b
  when "*" then a * b
  when "/"
    raise ArgumentError, "divisão por zero" if b.zero?
    a / b
  when "^" then a**b
  else raise ArgumentError, "operador desconhecido: #{op}"
  end
end

def raiz(a)
  raise ArgumentError, "raiz de número negativo" if a.negative?
  Math.sqrt(a)
end

def numero(texto)
  Float(texto)
rescue ArgumentError
  raise ArgumentError, "número inválido: #{texto}"
end

def avaliar(linha)
  partes = linha.split
  return raiz(numero(partes[1])) if partes.size == 2 && partes[0] == "sqrt"
  return calcular(numero(partes[0]), partes[1], numero(partes[2])) if partes.size == 3

  raise ArgumentError, "formato inválido (use: a op b  ou  sqrt a)"
end

puts "Calculadora Ruby — operações: + - * / ^ sqrt | 'sair' para sair"
loop do
  print "> "
  entrada = $stdin.gets
  break if entrada.nil?

  linha = entrada.strip
  break if linha == "sair"
  next if linha.empty?

  begin
    puts "= #{avaliar(linha)}"
  rescue ArgumentError => e
    puts "Erro: #{e.message}"
  end
end
