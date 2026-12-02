<div align="center">

# 🧮 Calc

**A mesma calculadora escrita em 12 linguagens de programação.**
Cada uma tem uma versão de terminal e uma versão visual, com janela, visor e botões.

<br>

![Python](https://img.shields.io/badge/Python-3776AB?style=for-the-badge&logo=python&logoColor=white)
![JavaScript](https://img.shields.io/badge/JavaScript-F7DF1E?style=for-the-badge&logo=javascript&logoColor=black)
![TypeScript](https://img.shields.io/badge/TypeScript-3178C6?style=for-the-badge&logo=typescript&logoColor=white)
![Java](https://img.shields.io/badge/Java-ED8B00?style=for-the-badge&logo=openjdk&logoColor=white)
![Kotlin](https://img.shields.io/badge/Kotlin-7F52FF?style=for-the-badge&logo=kotlin&logoColor=white)
![C#](https://img.shields.io/badge/C%23-512BD4?style=for-the-badge&logo=dotnet&logoColor=white)
<br>
![C](https://img.shields.io/badge/C-A8B9CC?style=for-the-badge&logo=c&logoColor=black)
![C++](https://img.shields.io/badge/C%2B%2B-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)
![Go](https://img.shields.io/badge/Go-00ADD8?style=for-the-badge&logo=go&logoColor=white)
![Rust](https://img.shields.io/badge/Rust-000000?style=for-the-badge&logo=rust&logoColor=white)
![PHP](https://img.shields.io/badge/PHP-777BB4?style=for-the-badge&logo=php&logoColor=white)
![Ruby](https://img.shields.io/badge/Ruby-CC342D?style=for-the-badge&logo=ruby&logoColor=white)

</div>

---

## 📸 Galeria

<table>
  <tr>
    <td align="center"><img src="docs/capturas/python.png" width="180" alt="Calculadora em Python"><br><b>Python</b><br><sub>Tkinter</sub></td>
    <td align="center"><img src="docs/capturas/javascript.png" width="180" alt="Calculadora em JavaScript"><br><b>JavaScript</b><br><sub>Navegador</sub></td>
    <td align="center"><img src="docs/capturas/typescript.png" width="180" alt="Calculadora em TypeScript"><br><b>TypeScript</b><br><sub>Navegador</sub></td>
    <td align="center"><img src="docs/capturas/php.png" width="180" alt="Calculadora em PHP"><br><b>PHP</b><br><sub>Servidor + navegador</sub></td>
  </tr>
  <tr>
    <td align="center"><img src="docs/capturas/java.png" width="180" alt="Calculadora em Java"><br><b>Java</b><br><sub>Swing</sub></td>
    <td align="center"><img src="docs/capturas/kotlin.png" width="180" alt="Calculadora em Kotlin"><br><b>Kotlin</b><br><sub>Swing</sub></td>
    <td align="center"><img src="docs/capturas/csharp.png" width="180" alt="Calculadora em C#"><br><b>C#</b><br><sub>Windows Forms</sub></td>
    <td align="center"><img src="docs/capturas/c.png" width="180" alt="Calculadora em C"><br><b>C</b><br><sub>API Win32</sub></td>
  </tr>
  <tr>
    <td align="center"><img src="docs/capturas/cpp.png" width="180" alt="Calculadora em C++"><br><b>C++</b><br><sub>API Win32</sub></td>
    <td align="center"><img src="docs/capturas/go.png" width="180" alt="Calculadora em Go"><br><b>Go</b><br><sub>Fyne</sub></td>
    <td align="center"><img src="docs/capturas/rust.png" width="180" alt="Calculadora em Rust"><br><b>Rust</b><br><sub>egui</sub></td>
    <td align="center"><img src="docs/capturas/ruby.png" width="180" alt="Calculadora em Ruby"><br><b>Ruby</b><br><sub>LibUI</sub></td>
  </tr>
</table>

---

## ✨ Recursos

Todas as versões visuais têm os mesmos botões e as mesmas regras:

```
┌───────────────────────┐
│                     0 │
├─────┬─────┬─────┬─────┤
│  C  │  ←  │  √  │  ^  │
│  7  │  8  │  9  │  ÷  │
│  4  │  5  │  6  │  ×  │
│  1  │  2  │  3  │  −  │
│  0  │  .  │  =  │  +  │
└─────┴─────┴─────┴─────┘
```

- ➕ **Operações:** soma, subtração, multiplicação, divisão, potência e raiz quadrada
- 🔗 **Contas encadeadas:** `2 + 3 × 4 =` é calculado da esquerda para a direita, como numa calculadora de mesa (`20`)
- ⌫ **Edição:** `C` limpa tudo e `←` apaga o último dígito
- ⚠️ **Erros no visor:** divisão por zero, raiz de número negativo e resultado inválido
- ⌨️ **Teclado:** números, `+ - * / ^ .`, `Enter` (=), `Backspace` (←), `Esc` (C) e `r` (√). Não vale para a versão em Ruby.

---

## 🚀 Como executar

### Versão visual

Entre na pasta `visual/` da linguagem e rode:

| Linguagem | Interface | Comando |
|:--|:--|:--|
| 🐍 **Python** | Tkinter | `python calculadora_visual.py` |
| 🟨 **JavaScript** | Navegador | Abra o `index.html` com dois cliques |
| 🔷 **TypeScript** | Navegador | `npx -p typescript tsc` e depois abra o `index.html` |
| 🐘 **PHP** | Navegador | `php -S localhost:8000` e depois acesse http://localhost:8000 |
| ☕ **Java** | Swing | `java CalculadoraVisual.java` |
| 🟣 **Kotlin** | Swing | `kotlinc CalculadoraVisual.kt -include-runtime -d calculadora_visual.jar`<br>`java -jar calculadora_visual.jar` |
| 💜 **C#** | Windows Forms | `dotnet run` |
| 🔵 **C** | API Win32 | `.\compilar.bat` e depois `.\calculadora_visual.exe` |
| 🔵 **C++** | API Win32 | `.\compilar.bat` e depois `.\calculadora_visual.exe` |
| 🐹 **Go** | Fyne | `go run .` |
| 🦀 **Rust** | egui | `cargo run --release` |
| 💎 **Ruby** | LibUI | `gem install libui` (uma vez) e depois `ruby calculadora_visual.rb` |

> [!NOTE]
> As versões em C, C++ e C# usam a API do Windows e só rodam no Windows.
> Na primeira vez, Go e Rust levam alguns minutos para compilar. A versão visual em Rust precisa do MinGW no `PATH`.

### Versão de terminal

Na raiz da pasta da linguagem, digite uma conta por linha:

```console
> 2 + 3
= 5
> 10 / 0
Erro: divisão por zero
> sqrt 16
= 4
> sair
```

<details>
<summary><b>Ver os comandos de cada linguagem</b></summary>

<br>

| Linguagem | Comando |
|:--|:--|
| Python | `python calculadora.py` |
| JavaScript | `node calculadora.js` |
| TypeScript | `node calculadora.ts` (Node 23.6+) ou `npx tsx calculadora.ts` |
| Java | `java Calculadora.java` |
| Kotlin | `kotlinc Calculadora.kt -include-runtime -d calculadora.jar` e depois `java -jar calculadora.jar` |
| C# | `dotnet run` |
| C | `gcc calculadora.c -o calculadora -lm` e depois `.\calculadora` |
| C++ | `g++ -std=c++17 calculadora.cpp -o calculadora` e depois `.\calculadora` |
| Go | `go run .` |
| Rust | `cargo run` |
| PHP | `php calculadora.php` |
| Ruby | `ruby calculadora.rb` |

</details>

<details>
<summary><b>Instalar as ferramentas no Windows (winget)</b></summary>

<br>

```powershell
winget install --id EclipseAdoptium.Temurin.21.JDK   -e   # Java (também necessário para Kotlin)
winget install --id Microsoft.DotNet.SDK.8           -e   # C#
winget install --id BrechtSanders.WinLibs.POSIX.UCRT -e   # C e C++ (gcc/g++)
winget install --id GoLang.Go                        -e   # Go
winget install --id Rustlang.Rustup                  -e   # Rust
winget install --id PHP.PHP.8.4                      -e   # PHP
winget install --id RubyInstallerTeam.RubyWithDevKit.3.4 -e   # Ruby
```

Para o Rust funcionar sem o Visual Studio, use a versão GNU: `rustup default stable-x86_64-pc-windows-gnu`.
O compilador do Kotlin não está no winget. Baixe o `kotlin-compiler-*.zip` em [github.com/JetBrains/kotlin/releases](https://github.com/JetBrains/kotlin/releases) e coloque a pasta `bin` no `PATH`.

</details>

---

## 🗂️ Estrutura

```
Calc/
├── Python/
│   ├── calculadora.py            ← versão de terminal
│   └── visual/
│       └── calculadora_visual.py ← versão com janela
├── JavaScript/
├── TypeScript/
├── Java/
├── Kotlin/
├── CSharp/
├── C/
├── CPlusPlus/
├── Go/
├── Rust/
├── PHP/
├── Ruby/
└── docs/capturas/                ← imagens deste README
```

Todas as pastas seguem o mesmo padrão: a versão de terminal fica na raiz da pasta e a versão visual fica em `visual/`.

## 🧠 Como o código funciona

Em todas as linguagens, a lógica da calculadora fica separada da interface:

```
 clique ou tecla  ──►  Calculadora.pressionar(tecla)  ──►  atualiza o visor
```

A classe `Calculadora` guarda o estado (o número no visor, o valor acumulado e o operador pendente) e tem um único método público, `pressionar(tecla)`. A janela só repassa cada clique para esse método e mostra o resultado. Por isso dá para comparar as linguagens lado a lado: a lógica é a mesma, só muda a sintaxe e a biblioteca de interface.

## 💡 Ideias para evoluir

- [ ] Respeitar a precedência dos operadores (`2 + 3 × 4 = 14`)
- [ ] Parênteses
- [ ] Memória (`M+`, `M−`, `MR`) e histórico de contas
- [ ] Testes automatizados da classe `Calculadora` em cada linguagem
- [ ] Tema claro/escuro
