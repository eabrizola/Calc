/* Calculadora visual em C (API Win32).
 * Compilar: compilar.bat   (gera calculadora_visual.exe)
 * Teclado: números, + - * / ^ .  Enter (=)  Backspace (apagar)  Esc (limpar)  r (raiz)
 */
#ifndef UNICODE
#define UNICODE
#endif
#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <wchar.h>

#define MAX_DIGITOS 15
#define TAM_VISOR 64
#define ID_PRIMEIRO_BOTAO 100

/* Cada caractere é uma tecla; ROTULOS tem o texto mostrado no botão correspondente. */
static const wchar_t TECLAS[] = L"C<r^789/456*123-0.=+";
static const wchar_t *ROTULOS[] = {
    L"C", L"←", L"√", L"^",
    L"7", L"8", L"9", L"÷",
    L"4", L"5", L"6", L"×",
    L"1", L"2", L"3", L"−",
    L"0", L".", L"=", L"+",
};
#define NUM_TECLAS 20

/* ---------- Estado e regras da calculadora (sem interface) ---------- */

typedef struct {
    wchar_t visor[TAM_VISOR];
    double acumulado;
    wchar_t operador; /* 0 = nenhum */
    int substituir;   /* o próximo dígito substitui o visor */
    int pronto;       /* o visor contém um segundo operando digitado */
    int erro;
} Calculadora;

static void limpar(Calculadora *c) {
    wcscpy(c->visor, L"0");
    c->acumulado = 0;
    c->operador = 0;
    c->substituir = 1;
    c->pronto = 0;
    c->erro = 0;
}

/* As funções que podem falhar retornam a mensagem de erro, ou NULL em caso de sucesso. */
static const wchar_t *calcular(double a, wchar_t op, double b, double *r) {
    switch (op) {
        case L'+': *r = a + b; return NULL;
        case L'-': *r = a - b; return NULL;
        case L'*': *r = a * b; return NULL;
        case L'/':
            if (b == 0) return L"Divisão por zero";
            *r = a / b;
            return NULL;
        case L'^': *r = pow(a, b); return NULL;
        default: return L"Operador inválido";
    }
}

static const wchar_t *mostrar(Calculadora *c, double r) {
    if (!isfinite(r)) return L"Resultado inválido";
    if (r == 0) r = 0; /* evita mostrar "-0" */
    if (r == floor(r) && fabs(r) < 1e15)
        swprintf(c->visor, TAM_VISOR, L"%.0f", r);
    else
        swprintf(c->visor, TAM_VISOR, L"%.12g", r);
    c->substituir = 1;
    return NULL;
}

static double numero(const Calculadora *c) {
    return wcstod(c->visor, NULL);
}

static void digito(Calculadora *c, wchar_t d) {
    size_t n = wcslen(c->visor);
    if (c->substituir) {
        if (d == L'.') {
            wcscpy(c->visor, L"0.");
        } else {
            c->visor[0] = d;
            c->visor[1] = 0;
        }
        c->substituir = 0;
    } else if (d == L'.') {
        if (!wcschr(c->visor, L'.')) wcscat(c->visor, L".");
    } else if (wcscmp(c->visor, L"0") == 0) {
        c->visor[0] = d;
    } else if (n < MAX_DIGITOS) {
        c->visor[n] = d;
        c->visor[n + 1] = 0;
    }
    c->pronto = 1;
}

static void apagar(Calculadora *c) {
    if (c->substituir) return;
    c->visor[wcslen(c->visor) - 1] = 0;
    if (c->visor[0] == 0 || wcscmp(c->visor, L"-") == 0) wcscpy(c->visor, L"0");
}

static void pressionar(Calculadora *c, wchar_t tecla) {
    const wchar_t *erro = NULL;
    int ehDigito = (tecla >= L'0' && tecla <= L'9') || tecla == L'.';
    double r = 0;

    if (tecla == L'C') {
        limpar(c);
        return;
    }
    if (c->erro) {
        if (!ehDigito) return;
        limpar(c);
    }

    if (ehDigito) {
        digito(c, tecla);
    } else if (tecla == L'<') {
        apagar(c);
    } else if (tecla == L'r') {
        double v = numero(c);
        if (v < 0) {
            erro = L"Raiz de negativo";
        } else {
            erro = mostrar(c, sqrt(v));
            c->pronto = 1;
        }
    } else if (tecla == L'=') {
        if (c->operador) {
            erro = calcular(c->acumulado, c->operador, numero(c), &r);
            if (!erro) erro = mostrar(c, r);
            c->operador = 0;
            c->pronto = 0;
        }
    } else { /* + - * / ^ */
        if (c->operador && c->pronto) {
            erro = calcular(c->acumulado, c->operador, numero(c), &r);
            if (!erro) erro = mostrar(c, r);
            c->acumulado = r;
        } else if (!c->operador) {
            c->acumulado = numero(c);
        }
        c->operador = tecla;
        c->substituir = 1;
        c->pronto = 0;
    }

    if (erro) {
        wcscpy(c->visor, erro);
        c->erro = 1;
    }
}

static wchar_t teclaDoCaractere(wchar_t ch) {
    if (ch != 0 && wcschr(L"0123456789+-*/^.=", ch)) return ch;
    switch (ch) {
        case L',': return L'.';
        case L'\r': return L'=';
        case L'\b': return L'<';
        case 27: case L'c': case L'C': return L'C';
        case L'r': case L'R': return L'r';
        default: return 0;
    }
}

/* ---------- Interface (janela Win32) ---------- */

static Calculadora calc;
static HWND hVisor;
static HFONT fonteVisor, fonteBotao;
static HBRUSH fundoVisor;

static void apertar(wchar_t tecla) {
    wchar_t texto[TAM_VISOR + 2];
    pressionar(&calc, tecla);
    swprintf(texto, TAM_VISOR + 2, L"%ls ", calc.visor); /* espaço = margem à direita */
    SetWindowTextW(hVisor, texto);
}

static HFONT criarFonte(int altura) {
    return CreateFontW(-altura, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
                       OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
                       DEFAULT_PITCH, L"Segoe UI");
}

static LRESULT CALLBACK janelaProc(HWND janela, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
    case WM_CREATE:
        fonteVisor = criarFonte(32);
        fonteBotao = criarFonte(24);
        fundoVisor = CreateSolidBrush(RGB(255, 255, 255));

        hVisor = CreateWindowW(L"STATIC", L"0 ", WS_CHILD | WS_VISIBLE | SS_RIGHT | SS_CENTERIMAGE,
                               10, 10, 300, 70, janela, NULL, NULL, NULL);
        SendMessageW(hVisor, WM_SETFONT, (WPARAM)fonteVisor, TRUE);

        for (int i = 0; i < NUM_TECLAS; i++) {
            HWND botao = CreateWindowW(L"BUTTON", ROTULOS[i], WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
                                       10 + (i % 4) * 76, 90 + (i / 4) * 66, 72, 62, janela,
                                       (HMENU)(INT_PTR)(ID_PRIMEIRO_BOTAO + i), NULL, NULL);
            SendMessageW(botao, WM_SETFONT, (WPARAM)fonteBotao, TRUE);
        }
        return 0;

    case WM_COMMAND: {
        int i = LOWORD(wp) - ID_PRIMEIRO_BOTAO;
        if (i >= 0 && i < NUM_TECLAS) {
            apertar(TECLAS[i]);
            SetFocus(janela); /* devolve o foco à janela para o teclado continuar funcionando */
        }
        return 0;
    }

    case WM_CTLCOLORSTATIC:
        if ((HWND)lp == hVisor) {
            SetBkColor((HDC)wp, RGB(255, 255, 255));
            return (LRESULT)fundoVisor;
        }
        break;

    case WM_DESTROY:
        DeleteObject(fonteVisor);
        DeleteObject(fonteBotao);
        DeleteObject(fundoVisor);
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(janela, msg, wp, lp);
}

/* Ativa o manifesto embutido (recursos.rc), que pede os controles visuais modernos.
 * Sem isso, os botões ficam com a aparência do Windows 95. */
static void ativarVisualModerno(HINSTANCE instancia) {
    ACTCTXW contexto = {0};
    ULONG_PTR cookie;
    contexto.cbSize = sizeof contexto;
    contexto.dwFlags = ACTCTX_FLAG_HMODULE_VALID | ACTCTX_FLAG_RESOURCE_NAME_VALID;
    contexto.hModule = instancia;
    contexto.lpResourceName = MAKEINTRESOURCEW(2);
    HANDLE h = CreateActCtxW(&contexto);
    if (h != INVALID_HANDLE_VALUE) ActivateActCtx(h, &cookie);
}

int WINAPI wWinMain(HINSTANCE instancia, HINSTANCE anterior, PWSTR linhaDeComando, int mostrarJanela) {
    (void)anterior;
    (void)linhaDeComando;
    ativarVisualModerno(instancia);
    limpar(&calc);

    WNDCLASSW classe = {0};
    classe.lpfnWndProc = janelaProc;
    classe.hInstance = instancia;
    classe.lpszClassName = L"CalculadoraC";
    classe.hCursor = LoadCursorW(NULL, (LPCWSTR)IDC_ARROW);
    classe.hIcon = LoadIconW(NULL, (LPCWSTR)IDI_APPLICATION);
    classe.hbrBackground = (HBRUSH)(COLOR_BTNFACE + 1);
    RegisterClassW(&classe);

    DWORD estilo = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX;
    RECT area = {0, 0, 320, 426};
    AdjustWindowRect(&area, estilo, FALSE);
    HWND janela = CreateWindowW(classe.lpszClassName, L"Calculadora C", estilo, CW_USEDEFAULT, CW_USEDEFAULT,
                                area.right - area.left, area.bottom - area.top, NULL, NULL, instancia, NULL);
    ShowWindow(janela, mostrarJanela);
    UpdateWindow(janela);

    MSG m;
    while (GetMessageW(&m, NULL, 0, 0) > 0) {
        /* Intercepta as teclas digitadas antes de qualquer botão recebê-las. */
        if (m.message == WM_CHAR) {
            wchar_t tecla = teclaDoCaractere((wchar_t)m.wParam);
            if (tecla) {
                apertar(tecla);
                continue;
            }
        }
        TranslateMessage(&m);
        DispatchMessageW(&m);
    }
    return (int)m.wParam;
}
