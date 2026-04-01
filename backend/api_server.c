#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stddef.h>
#include <microhttpd.h>
#include <json-c/json.h>
#include "transacao.h"

#define PORT 9090
#define POST_BUFFER_SIZE 4096

Portfolio *portfolio;

typedef struct {
    char data[POST_BUFFER_SIZE];
    size_t size;
} ConnectionInfo;

static enum MHD_Result handle_request(
    void *cls,
    struct MHD_Connection *connection,
    const char *url,
    const char *method,
    const char *version,
    const char *upload_data,
    size_t *upload_data_size,
    void **con_cls
) {
    struct MHD_Response *response;
    int ret;

    /* CORS preflight */
    if (strcmp(method, "OPTIONS") == 0) {
        response = MHD_create_response_from_buffer(0, "", MHD_RESPMEM_PERSISTENT);
        MHD_add_response_header(response, "Access-Control-Allow-Origin", "*");
        MHD_add_response_header(response, "Access-Control-Allow-Headers", "Content-Type");
        MHD_add_response_header(response, "Access-Control-Allow-Methods", "GET, POST, OPTIONS");
        ret = MHD_queue_response(connection, MHD_HTTP_OK, response);
        MHD_destroy_response(response);
        return ret;
    }

    /* Inicialização da conexão */
    if (*con_cls == NULL) {
        ConnectionInfo *con_info = malloc(sizeof(ConnectionInfo));
        con_info->size = 0;
        *con_cls = con_info;
        return MHD_YES;
    }

    ConnectionInfo *con_info = *con_cls;

    /* Recebendo dados POST */
    if (strcmp(method, "POST") == 0 && strcmp(url, "/api/transacao") == 0) {

        if (*upload_data_size != 0) {
            memcpy(con_info->data + con_info->size, upload_data, *upload_data_size);
            con_info->size += *upload_data_size;
            con_info->data[con_info->size] = '\0';
            *upload_data_size = 0;
            return MHD_YES;
        }

        json_object *json = json_tokener_parse(con_info->data);
        if (!json) {
            const char *erro = "{\"erro\":\"JSON inválido\"}";
            response = MHD_create_response_from_buffer(strlen(erro), (void*)erro, MHD_RESPMEM_PERSISTENT);
            MHD_add_response_header(response, "Content-Type", "application/json");
            MHD_add_response_header(response, "Access-Control-Allow-Origin", "*");
            ret = MHD_queue_response(connection, MHD_HTTP_BAD_REQUEST, response);
            MHD_destroy_response(response);
            return ret;
        }

        Transacao t;

        strcpy(t.descricao, json_object_get_string(
            json_object_object_get(json, "descricao")));

        strcpy(t.tipo, json_object_get_string(
            json_object_object_get(json, "tipo")));

        strcpy(t.data, json_object_get_string(
            json_object_object_get(json, "data")));

        t.valor = json_object_get_double(
            json_object_object_get(json, "valor"));

        adicionar_transacao(portfolio, t);

        json_object *resp = json_object_new_object();
        json_object_object_add(resp, "mensagem",
            json_object_new_string("Transação salva com sucesso"));

        const char *json_str = json_object_to_json_string(resp);

        response = MHD_create_response_from_buffer(
            strlen(json_str),
            (void*)json_str,
            MHD_RESPMEM_MUST_COPY
        );

        MHD_add_response_header(response, "Content-Type", "application/json");
        MHD_add_response_header(response, "Access-Control-Allow-Origin", "*");

        ret = MHD_queue_response(connection, MHD_HTTP_OK, response);

        MHD_destroy_response(response);
        json_object_put(resp);
        json_object_put(json);

        return ret;
    }

    /* Endpoint resumo financeiro */
    if (strcmp(method, "GET") == 0 && strcmp(url, "/api/resumo") == 0) {

        double entradas = calcular_total_entradas(portfolio);
        double saidas = calcular_total_saidas(portfolio);
        double saldo = calcular_saldo(portfolio);

        json_object *json_resp = json_object_new_object();

        json_object_object_add(json_resp, "entradas",
            json_object_new_double(entradas));

        json_object_object_add(json_resp, "saidas",
            json_object_new_double(saidas));

        json_object_object_add(json_resp, "saldo",
            json_object_new_double(saldo));

        json_object_object_add(json_resp, "status",
            json_object_new_string(saldo >= 0 ? "superavit" : "deficit"));

        const char *json_str = json_object_to_json_string(json_resp);

        response = MHD_create_response_from_buffer(
            strlen(json_str),
            (void*)json_str,
            MHD_RESPMEM_MUST_COPY
        );

        MHD_add_response_header(response, "Content-Type", "application/json");
        MHD_add_response_header(response, "Access-Control-Allow-Origin", "*");

        ret = MHD_queue_response(connection, MHD_HTTP_OK, response);

        MHD_destroy_response(response);
        json_object_put(json_resp);

        return ret;
    }

    /* Rota não encontrada */
    const char *notfound = "{\"erro\":\"Rota não encontrada\"}";
    response = MHD_create_response_from_buffer(strlen(notfound), (void*)notfound, MHD_RESPMEM_PERSISTENT);

    MHD_add_response_header(response, "Content-Type", "application/json");
    MHD_add_response_header(response, "Access-Control-Allow-Origin", "*");

    ret = MHD_queue_response(connection, MHD_HTTP_NOT_FOUND, response);
    MHD_destroy_response(response);

    return ret;
}

int main() {

    portfolio = carregar_de_arquivo("financas.dat");

    struct MHD_Daemon *daemon;

    daemon = MHD_start_daemon(
        MHD_USE_INTERNAL_POLLING_THREAD,
        PORT,
        NULL,
        NULL,
        &handle_request,
        NULL,
        MHD_OPTION_END
    );

    if (daemon == NULL) {
        perror("Erro ao iniciar servidor");
        return 1;
    }

    printf("Servidor rodando em http://localhost:%d\n", PORT);

    getchar();

    salvar_em_arquivo(portfolio, "financas.dat");
    liberar_portfolio(portfolio);

    MHD_stop_daemon(daemon);

    return 0;
}
