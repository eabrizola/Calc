// Calculadora visual em C++ (API Win32).
// Compilar: compilar.bat   (gera calculadora_visual.exe)
// Teclado: números, + - * / ^ .  Enter (=)  Backspace (apagar)  Esc (limpar)  r (raiz)
#ifndef UNICODE
#define UNICODE
#endif
#include <windows.h>

#include <array>
#include <cmath>
#include <cwchar>
#include <optional>
#include <stdexcept>
#include <string>
#include <string_view>

namespace {

// Cada caractere é uma tecla; ROTULOS tem o texto mostrado no botão correspondente.
constexpr std::wstring_view TECLAS = L"C<r^789/456*123-0.=+";
constexpr std::array<const wchar_t*, 20> ROTULOS = {
    L"C", L"←", L"√", L"^",
    L"7", L"8", L"9", L"÷",
    L"4", L"5", L"6", L"×",
    L"1", L"2", L"3", L"−",
    L"0", L".", L"=", L"+",
};
constexpr std::size_t MAX_DIGITOS = 15;
constexpr int ID_PRIMEIRO_BOTAO = 100;

class ErroCalculo : public std::runtime_error {
public:
    explicit ErroCalculo(std::wstring mensagem)
        : std::runtime_error("erro de cálculo"), mensagem_(std::move(mensagem)) {}
    const std::wstring& mensagem() const { return mensagem_; }

private:
    std::wstring mensagem_;
};

double calcular(double a, wchar_t op, double b) {
    switch (op) {
        case L'+': return a + b;
        case L'-': return a - b;
        case L'*': return a * b;
        case L'/':
            if (b == 0) throw ErroCalculo(L"Divisão por zero");
            return a / b;
        case L'^': return std::pow(a, b);
        default: throw ErroCalculo(L"Operador inválido");
    }
}

std::wstring formatar(double r) {
    if (!std::isfinite(r)) throw ErroCalculo(L"Resultado inválido");
    if (r == 0) r = 0;  // evita mostrar "-0"
    wchar_t texto[64];
    if (r == std::floor(r) && std::fabs(r) < 1e15)
        std::swprintf(texto, 64, L"%.0f", r);
    else
        std::swprintf(texto, 64, L"%.12g", r);
    return texto;
}

std::optional<wchar_t> teclaDoCaractere(wchar_t ch) {
    if (ch != 0 && std::wstring_view(L"0123456789+-*/^.=").find(ch) != std::wstring_view::npos) return ch;
    switch (ch) {
        case L',': return L'.';
        case L'\r': return L'=';
        case L'\b': return L'<';
        case 27: case L'c': case L'C': return L'C';
        case L'r': case L'R': return L'r';
        default: return std::nullopt;
    }
}

// Estado e regras da calculadora, sem nada de interface.
class Calculadora {
public:
    const std::wstring& visor() const { return visor_; }

    void limpar() { *this = Calculadora(); }

    void pressionar(wchar_t tecla) {
        if (tecla == L'C') {
            limpar();
            return;
        }
        const bool ehDigito = (tecla >= L'0' && tecla <= L'9') || tecla == L'.';
        if (erro_) {
            if (!ehDigito) return;
            limpar();
        }
        try {
            if (ehDigito) digito(tecla);
            else if (tecla == L'<') apagar();
            else if (tecla == L'r') raiz();
            else if (tecla == L'=') igual();
            else operacao(tecla);
        } catch (const ErroCalculo& e) {
            visor_ = e.mensagem();
            erro_ = true;
        }
    }

private:
    std::wstring visor_ = L"0";
    double acumulado_ = 0;
    std::optional<wchar_t> operador_;
    bool substituir_ = true;  // o próximo dígito substitui o visor
    bool pronto_ = false;     // o visor contém um segundo operando digitado
    bool erro_ = false;

    double numero() const { return std::wcstod(visor_.c_str(), nullptr); }

    void mostrar(double r) {
        visor_ = formatar(r);
        substituir_ = true;
    }

    void digito(wchar_t d) {
        if (substituir_) {
            visor_ = d == L'.' ? L"0." : std::wstring(1, d);
            substituir_ = false;
        } else if (d == L'.') {
            if (visor_.find(L'.') == std::wstring::npos) visor_ += L'.';
        } else if (visor_ == L"0") {
            visor_ = std::wstring(1, d);
        } else if (visor_.size() < MAX_DIGITOS) {
            visor_ += d;
        }
        pronto_ = true;
    }

    void apagar() {
        if (substituir_) return;
        visor_.pop_back();
        if (visor_.empty() || visor_ == L"-") visor_ = L"0";
    }

    void raiz() {
        const double v = numero();
        if (v < 0) throw ErroCalculo(L"Raiz de negativo");
        mostrar(std::sqrt(v));
        pronto_ = true;
    }

    void operacao(wchar_t op) {
        if (operador_ && pronto_) {
            const double r = calcular(acumulado_, *operador_, numero());
            mostrar(r);
            acumulado_ = r;
        } else if (!operador_) {
            acumulado_ = numero();
        }
        operador_ = op;
        substituir_ = true;
        pronto_ = false;
    }

    void igual() {
        if (!operador_) return;
        const double r = calcular(acumulado_, *operador_, numero());
        operador_.reset();
        pronto_ = false;
        mostrar(r);
    }
};

// Janela Win32 que mostra a calculadora.
class Janela {
public:
    explicit Janela(HINSTANCE instancia) {
        WNDCLASSW classe{};
        classe.lpfnWndProc = &Janela::procedimento;
        classe.hInstance = instancia;
        classe.lpszClassName = L"CalculadoraCpp";
        classe.hCursor = LoadCursorW(nullptr, reinterpret_cast<LPCWSTR>(IDC_ARROW));
        classe.hIcon = LoadIconW(nullptr, reinterpret_cast<LPCWSTR>(IDI_APPLICATION));
        classe.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_BTNFACE + 1);
        RegisterClassW(&classe);

        const DWORD estilo = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX;
        RECT area{0, 0, 320, 426};
        AdjustWindowRect(&area, estilo, FALSE);
        CreateWindowW(classe.lpszClassName, L"Calculadora C++", estilo, CW_USEDEFAULT, CW_USEDEFAULT,
                      area.right - area.left, area.bottom - area.top, nullptr, nullptr, instancia, this);
    }

    ~Janela() {
        DeleteObject(fonteVisor_);
        DeleteObject(fonteBotao_);
        DeleteObject(fundoVisor_);
    }

    Janela(const Janela&) = delete;
    Janela& operator=(const Janela&) = delete;

    int executar(int mostrarJanela) {
        ShowWindow(hwnd_, mostrarJanela);
        UpdateWindow(hwnd_);
        MSG m;
        while (GetMessageW(&m, nullptr, 0, 0) > 0) {
            // Intercepta as teclas digitadas antes de qualquer botão recebê-las.
            if (m.message == WM_CHAR) {
                if (auto tecla = teclaDoCaractere(static_cast<wchar_t>(m.wParam))) {
                    apertar(*tecla);
                    continue;
                }
            }
            TranslateMessage(&m);
            DispatchMessageW(&m);
        }
        return static_cast<int>(m.wParam);
    }

private:
    HWND hwnd_ = nullptr;
    HWND visor_ = nullptr;
    HFONT fonteVisor_ = criarFonte(32);
    HFONT fonteBotao_ = criarFonte(24);
    HBRUSH fundoVisor_ = CreateSolidBrush(RGB(255, 255, 255));
    Calculadora calc_;

    static HFONT criarFonte(int altura) {
        return CreateFontW(-altura, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
                           OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
                           DEFAULT_PITCH, L"Segoe UI");
    }

    void apertar(wchar_t tecla) {
        calc_.pressionar(tecla);
        SetWindowTextW(visor_, (calc_.visor() + L" ").c_str());  // espaço = margem à direita
    }

    void criarControles() {
        visor_ = CreateWindowW(L"STATIC", L"0 ", WS_CHILD | WS_VISIBLE | SS_RIGHT | SS_CENTERIMAGE,
                               10, 10, 300, 70, hwnd_, nullptr, nullptr, nullptr);
        SendMessageW(visor_, WM_SETFONT, reinterpret_cast<WPARAM>(fonteVisor_), TRUE);

        for (int i = 0; i < static_cast<int>(ROTULOS.size()); i++) {
            HWND botao = CreateWindowW(L"BUTTON", ROTULOS[i], WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
                                       10 + (i % 4) * 76, 90 + (i / 4) * 66, 72, 62, hwnd_,
                                       reinterpret_cast<HMENU>(static_cast<INT_PTR>(ID_PRIMEIRO_BOTAO + i)),
                                       nullptr, nullptr);
            SendMessageW(botao, WM_SETFONT, reinterpret_cast<WPARAM>(fonteBotao_), TRUE);
        }
    }

    LRESULT tratar(UINT msg, WPARAM wp, LPARAM lp) {
        switch (msg) {
            case WM_CREATE:
                criarControles();
                return 0;
            case WM_COMMAND: {
                const int i = LOWORD(wp) - ID_PRIMEIRO_BOTAO;
                if (i >= 0 && i < static_cast<int>(TECLAS.size())) {
                    apertar(TECLAS[i]);
                    SetFocus(hwnd_);  // devolve o foco à janela para o teclado continuar funcionando
                }
                return 0;
            }
            case WM_CTLCOLORSTATIC:
                if (reinterpret_cast<HWND>(lp) == visor_) {
                    SetBkColor(reinterpret_cast<HDC>(wp), RGB(255, 255, 255));
                    return reinterpret_cast<LRESULT>(fundoVisor_);
                }
                break;
            case WM_DESTROY:
                PostQuitMessage(0);
                return 0;
        }
        return DefWindowProcW(hwnd_, msg, wp, lp);
    }

    // O Windows chama uma função estática; ela repassa a mensagem para o objeto Janela.
    static LRESULT CALLBACK procedimento(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
        if (msg == WM_NCCREATE) {
            auto* criacao = reinterpret_cast<CREATESTRUCTW*>(lp);
            auto* janela = static_cast<Janela*>(criacao->lpCreateParams);
            janela->hwnd_ = hwnd;
            SetWindowLongPtrW(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(janela));
        }
        auto* janela = reinterpret_cast<Janela*>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));
        return janela ? janela->tratar(msg, wp, lp) : DefWindowProcW(hwnd, msg, wp, lp);
    }
};

// Ativa o manifesto embutido (recursos.rc), que pede os controles visuais modernos.
// Sem isso, os botões ficam com a aparência do Windows 95.
void ativarVisualModerno(HINSTANCE instancia) {
    ACTCTXW contexto{};
    contexto.cbSize = sizeof contexto;
    contexto.dwFlags = ACTCTX_FLAG_HMODULE_VALID | ACTCTX_FLAG_RESOURCE_NAME_VALID;
    contexto.hModule = instancia;
    contexto.lpResourceName = MAKEINTRESOURCEW(2);
    HANDLE h = CreateActCtxW(&contexto);
    ULONG_PTR cookie;
    if (h != INVALID_HANDLE_VALUE) ActivateActCtx(h, &cookie);
}

}  // namespace

int WINAPI wWinMain(HINSTANCE instancia, HINSTANCE, PWSTR, int mostrarJanela) {
    ativarVisualModerno(instancia);
    Janela janela(instancia);
    return janela.executar(mostrarJanela);
}
