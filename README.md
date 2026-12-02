# Calculadora em várias linguagens

Cada pasta de linguagem tem duas versões:

- **Terminal** (na raiz da pasta): lê uma expressão por linha, como `2 + 3` ou `sqrt 16`.
- **Visual** (na subpasta `visual/`): janela com visor e botões, como uma calculadora de verdade.

## Versão visual

Todas têm os mesmos botões e as mesmas regras:

```
 C   ←   √   ^
 7   8   9   ÷
 4   5   6   ×
 1   2   3   −
 0   .   =   +
```

- Contas encadeadas: `2 + 3 × 4 =` calcula da esquerda para a direita (`20`), como uma calculadora de mesa.
- `C` limpa tudo, `←` apaga o último dígito e `√` tira a raiz do número no visor.
- Erros (divisão por zero, raiz de negativo, resultado inválido) aparecem no visor. Digite um número para recomeçar.
- Teclado: números, `+ - * / ^ .`, Enter (`=`), Backspace (`←`), Esc (`C`) e `r` (`√`). Não vale para a versão em Ruby.

Rode os comandos **dentro da pasta `visual/`** de cada linguagem:

| Linguagem | Interface | Comando |
|---|---|---|
| Python | Tkinter | `python calculadora_visual.py` |
| JavaScript | Navegador | Abra `index.html` com dois cliques |
| TypeScript | Navegador | `npx -p typescript tsc` e depois abra `index.html` |
| PHP | Navegador (cálculo no servidor) | `php -S localhost:8000` e depois abra http://localhost:8000 |
| Java | Swing | `java CalculadoraVisual.java` |
| Kotlin | Swing | `kotlinc CalculadoraVisual.kt -include-runtime -d calculadora_visual.jar` e depois `java -jar calculadora_visual.jar` |
| C# | Windows Forms | `dotnet run` |
| C | API Win32 | `.\compilar.bat` e depois `.\calculadora_visual.exe` |
| C++ | API Win32 | `.\compilar.bat` e depois `.\calculadora_visual.exe` |
| Go | Fyne | `go run .` (a primeira compilação leva alguns minutos) |
| Rust | egui | `cargo run --release` (precisa do MinGW no PATH; a primeira compilação leva alguns minutos) |
| Ruby | LibUI | `gem install libui` (uma vez) e depois `ruby calculadora_visual.rb` |

Já deixei compilados: `C\visual\calculadora_visual.exe`, `CPlusPlus\visual\calculadora_visual.exe`, `Go\visual\calculadora_visual.exe`, `Rust\visual\target\release\calculadora_visual.exe` e `Kotlin\visual\calculadora_visual.jar`.

## Versão de terminal

```
> 2 + 3
= 5
> 10 / 0
Erro: divisão por zero
> sqrt 16
= 4
> sair
```

Operações: `+  -  *  /  ^` (formato `a op b`) e `sqrt a`. Digite `sair` para encerrar.

Rode os comandos na raiz da pasta de cada linguagem:

| Pasta | Requisito | Comando |
|---|---|---|
| `Python` | Python 3 | `python calculadora.py` |
| `JavaScript` | Node.js | `node calculadora.js` |
| `TypeScript` | Node.js 23.6+ (ou `npx tsx`) | `node calculadora.ts` |
| `Java` | JDK 11+ | `java Calculadora.java` |
| `CSharp` | .NET SDK 8+ | `dotnet run` |
| `C` | GCC (MinGW) | `gcc calculadora.c -o calculadora -lm` e depois `.\calculadora` |
| `CPlusPlus` | G++ (MinGW) | `g++ -std=c++17 calculadora.cpp -o calculadora` e depois `.\calculadora` |
| `Go` | Go 1.21+ | `go run .` |
| `Rust` | Rust (cargo) | `cargo run` |
| `Kotlin` | kotlinc + JDK | `kotlinc Calculadora.kt -include-runtime -d calculadora.jar` e depois `java -jar calculadora.jar` |
| `PHP` | PHP 8+ | `php calculadora.php` |
| `Ruby` | Ruby 3+ | `ruby calculadora.rb` |

## Como o código está organizado

Nas duas versões, a lógica fica separada da interface:

- **Terminal:** `calcular` (as operações), `raiz`, `numero` (converte texto para número) e `avaliar` (interpreta a linha).
- **Visual:** uma classe/estrutura `Calculadora` guarda o estado (visor, número acumulado, operador pendente) e tem um único método `pressionar(tecla)`. A janela só repassa cada clique para esse método e mostra o visor.

## Ideias para evoluir

- Expressões com vários operadores e parênteses (`2 + 3 * (4 - 1)`)
- Respeitar a precedência (`2 + 3 × 4 = 14`)
- Memória (`M+`, `MR`) e histórico
- Testes automatizados para a classe `Calculadora`
