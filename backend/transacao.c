#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "transacao.h"

Portfolio* criar_portfolio() {
    Portfolio *p = malloc(sizeof(Portfolio));
    p->quantidade = 0;
    return p;
}

void adicionar_transacao(Portfolio *p, Transacao t) {
    if (p->quantidade < MAX_TRANSACOES) {
        p->transacoes[p->quantidade++] = t;
    }
}

double calcular_total_entradas(Portfolio *p) {
    double total = 0;
    for (int i = 0; i < p->quantidade; i++) {
        if (strcmp(p->transacoes[i].tipo, "entrada") == 0) {
            total += p->transacoes[i].valor;
        }
    }
    return total;
}

double calcular_total_saidas(Portfolio *p) {
    double total = 0;
    for (int i = 0; i < p->quantidade; i++) {
        if (strcmp(p->transacoes[i].tipo, "saida") == 0) {
            total += p->transacoes[i].valor;
        }
    }
    return total;
}

double calcular_saldo(Portfolio *p) {
    return calcular_total_entradas(p) - calcular_total_saidas(p);
}

void salvar_em_arquivo(Portfolio *p, const char *arquivo) {
    FILE *f = fopen(arquivo, "wb");
    if (!f) return;

    fwrite(p, sizeof(Portfolio), 1, f);
    fclose(f);
}

Portfolio* carregar_de_arquivo(const char *arquivo) {
    FILE *f = fopen(arquivo, "rb");
    if (!f) return criar_portfolio();

    Portfolio *p = malloc(sizeof(Portfolio));
    fread(p, sizeof(Portfolio), 1, f);
    fclose(f);

    return p;
}

void liberar_portfolio(Portfolio *p) {
    free(p);
}
