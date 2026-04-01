#ifndef TRANSACAO_H
#define TRANSACAO_H

#define MAX_TRANSACOES 1000

typedef struct {
    char descricao[100];
    char tipo[20];
    char data[20];
    double valor;
} Transacao;

typedef struct {
    Transacao transacoes[MAX_TRANSACOES];
    int quantidade;
} Portfolio;

Portfolio* criar_portfolio();
void adicionar_transacao(Portfolio *p, Transacao t);

double calcular_total_entradas(Portfolio *p);
double calcular_total_saidas(Portfolio *p);
double calcular_saldo(Portfolio *p);

void salvar_em_arquivo(Portfolio *p, const char *arquivo);
Portfolio* carregar_de_arquivo(const char *arquivo);

void liberar_portfolio(Portfolio *p);

#endif
