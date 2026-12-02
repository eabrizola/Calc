/* Calculadora de terminal em C.
 * Uso: digite "2 + 3", "10 / 4", "2 ^ 8", "sqrt 9" ou "sair".
 * Compilar: gcc calculadora.c -o calculadora -lm
 */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Buffer para mensagens de erro que incluem o texto digitado. */
static char mensagem[300];

/* Retorna 0 em sucesso; em erro, preenche *erro e retorna -1. */
static int calcular(double a, char op, double b, double *res, const char **erro) {
    switch (op) {
        case '+': *res = a + b; return 0;
        case '-': *res = a - b; return 0;
        case '*': *res = a * b; return 0;
        case '/':
            if (b == 0) { *erro = "divisão por zero"; return -1; }
            *res = a / b; return 0;
        case '^': *res = pow(a, b); return 0;
        default:
            snprintf(mensagem, sizeof mensagem, "operador desconhecido: %c", op);
            *erro = mensagem;
            return -1;
    }
}

static int raiz(double a, double *res, const char **erro) {
    if (a < 0) { *erro = "raiz de número negativo"; return -1; }
    *res = sqrt(a);
    return 0;
}

static int numero(const char *texto, double *n, const char **erro) {
    char *fim;
    *n = strtod(texto, &fim);
    if (fim == texto || *fim != '\0') {
        snprintf(mensagem, sizeof mensagem, "número inválido: %s", texto);
        *erro = mensagem;
        return -1;
    }
    return 0;
}

static int avaliar(const char *linha, double *res, const char **erro) {
    char copia[256];
    char *partes[4];
    int qtd = 0;

    snprintf(copia, sizeof copia, "%s", linha);
    for (char *p = strtok(copia, " \t"); p && qtd < 4; p = strtok(NULL, " \t"))
        partes[qtd++] = p;

    double a, b;
    if (qtd == 2 && strcmp(partes[0], "sqrt") == 0) {
        if (numero(partes[1], &a, erro) != 0) return -1;
        return raiz(a, res, erro);
    }
    if (qtd == 3) {
        if (numero(partes[0], &a, erro) != 0) return -1;
        if (numero(partes[2], &b, erro) != 0) return -1;
        if (strlen(partes[1]) != 1) {
            snprintf(mensagem, sizeof mensagem, "operador desconhecido: %s", partes[1]);
            *erro = mensagem;
            return -1;
        }
        return calcular(a, partes[1][0], b, res, erro);
    }
    *erro = "formato inválido (use: a op b  ou  sqrt a)";
    return -1;
}

int main(void) {
    char linha[256];
    printf("Calculadora C — operações: + - * / ^ sqrt | 'sair' para sair\n");
    while (1) {
        printf("> ");
        fflush(stdout);
        if (!fgets(linha, sizeof linha, stdin)) break;
        linha[strcspn(linha, "\r\n")] = '\0';
        if (strcmp(linha, "sair") == 0) break;
        if (linha[0] == '\0') continue;

        double res;
        const char *erro = NULL;
        if (avaliar(linha, &res, &erro) == 0)
            printf("= %g\n", res);
        else
            printf("Erro: %s\n", erro);
    }
    return 0;
}
