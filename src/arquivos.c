#include "../include/arquivos.h"
#include "../include/conf.h"
#include "../include/listas.h"
#include "../include/relatorios.h"
#include "../include/utils.h"
#include <stdio.h>
#include <stdlib.h>

void salvar_dados_peixes(no_peixe_t *peixe)
{
    FILE *fp = NULL;

    fp = fopen(ARQ_PEIXES, "wb");

    if (!fp) return;

    while (peixe) {
        fwrite(&peixe->peixe, sizeof(peixe_t), 1, fp);
        peixe = peixe->prox;
    }

    fclose(fp);
}

void salvar_dados_clientes(no_cliente_t *cliente)
{
    FILE *fp = NULL;

    fp = fopen(ARQ_CLIENTES, "wb");

    if (!fp) return;

    while (cliente) {
        fwrite(&cliente->cliente, sizeof(cliente_t), 1, fp);
        cliente = cliente->prox;
    }

    fclose(fp);

}

void salvar_dados_vendas(no_venda_t *venda)
{
    FILE *fp = NULL;

    fp = fopen(ARQ_VENDAS, "wb");

    if (!fp) return;

    while (venda) {
        fwrite(&venda->venda, sizeof(venda_t), 1, fp);
        venda = venda->prox;
    }

    fclose(fp);

}

void ler_dados_peixes(controle_lista_peixes_t *controle)
{
    FILE *fp = NULL;

    fp = fopen(ARQ_PEIXES, "rb");

    if (!fp) return;

    peixe_t novo_peixe;
    no_peixe_t *novo_no_peixe = NULL;

    // Percorrer o arquivo binário
    while (!feof(fp)) {        
        fread(&novo_peixe, sizeof(peixe_t), 1, fp);
        if (!feof(fp)) {
            novo_no_peixe = criar_novo_no_peixe(novo_peixe);
            inserir_no_lista_peixe(controle, novo_no_peixe);
        }

    }

    fclose(fp);
}
void ler_dados_clientes(controle_lista_clientes_t *controle)
{
    FILE *fp = NULL;

    fp = fopen(ARQ_CLIENTES, "rb");

    if (!fp) return;

    cliente_t novo_cliente;
    no_cliente_t *novo_no_cliente = NULL;

    // Percorrer o arquivo binário
    while (!feof(fp)) {        
        fread(&novo_cliente, sizeof(cliente_t), 1, fp);
        if (!feof(fp)) {
            novo_no_cliente = criar_novo_no_cliente(novo_cliente);
            inserir_no_lista_cliente(controle, novo_no_cliente);
        }

    }

    fclose(fp);

}
void ler_dados_vendas(controle_lista_vendas_t *controle)
{
    FILE *fp = NULL;

    fp = fopen(ARQ_VENDAS, "rb");

    if (!fp) return;

    venda_t novo_venda;
    no_venda_t *novo_no_venda = NULL;

    // Percorrer o arquivo binário
    while (!feof(fp)) {        
        fread(&novo_venda, sizeof(venda_t), 1, fp);
        if (!feof(fp)) {
            novo_no_venda = criar_novo_no_venda(novo_venda);
            inserir_no_lista_venda(controle, novo_no_venda);
        }

    }

    fclose(fp);

}

void exportar_dados_peixes_csv(no_peixe_t *lista)
{
    FILE *fp = NULL;

    fp = fopen(PEIXES_CSV, "w");

    if (!fp) return;

    fprintf(fp, "ID Peixe; Espécie; QTD. Estoque; Valor Unitário\n");

    while (lista) {
        fprintf(fp, "%hhu;", lista->peixe.id);
        fprintf(fp, "%s;", lista->peixe.especie);
        fprintf(fp, "%.2f;", lista->peixe.qtd_estoque);
        fprintf(fp, "%.2f\n", lista->peixe.vlr_unitario);

        lista = lista->prox;
    }

    fclose(fp);

}

void exportar_dados_peixes_txt(no_peixe_t *lista)
{
    FILE *fp = NULL;

    fp = fopen(PEIXES_TXT, "w");

    if (!fp) return;

    while (lista) {
        mostrar_dados_peixe(lista->peixe, fp);
        lista = lista->prox;
    }

    fclose(fp);
}

void exportar_dados_peixes_html(no_peixe_t *lista)
{
    FILE *fp = NULL;

    fp = fopen(PEIXES_HTML, "w");

    if (!fp) return;

    fprintf(fp, "<html>\n");
    fprintf(fp, "<head><meta charset=\"UTF-8\"></head>\n");
    fprintf(fp, "<body>\n");
    fprintf(fp, "<table border=\"1\">\n");

    fprintf(fp, "<thead>\n");
    fprintf(fp, "<tr>");
    fprintf(fp, "<th>ID</th>");
    fprintf(fp, "<th>Espécie</th>");
    fprintf(fp, "<th>Estoque</th>");
    fprintf(fp, "<th>Valor Unitário</th>");
    fprintf(fp, "</tr>\n");
    fprintf(fp, "</thead>\n");

    fprintf(fp, "<tbody>\n");

    while (lista) {

        fprintf(fp, "<tr>");

        fprintf(fp, "<td>%hhu</td>", lista->peixe.id);
        fprintf(fp, "<td>%s</td>", lista->peixe.especie);
        fprintf(fp, "<td>%.2f</td>", lista->peixe.qtd_estoque);
        fprintf(fp, "<td>%.2f</td>", lista->peixe.vlr_unitario);

        fprintf(fp, "</tr>\n");

        lista = lista->prox;
    }

    fprintf(fp, "</tbody>\n");
    fprintf(fp, "</table>\n");
    fprintf(fp, "</body>\n");
    fprintf(fp, "</html>\n");

    fclose(fp);
}

void exportar_dados_clientes_csv(no_cliente_t *lista)
{
    FILE *fp = NULL;

    fp = fopen(CLIENTES_CSV, "w");

    if (!fp) return;

    fprintf(fp, "ID Cliente; Nome; Telefone; Status\n");

    while (lista) {
        fprintf(fp, "%hhu;", lista->cliente.id);
        fprintf(fp, "%s;", lista->cliente.nome);
        fprintf(fp, "%s;", lista->cliente.telefone);
        fprintf(fp, "%s\n", mostrar_status(lista->cliente));

        lista = lista->prox;
    }

    fclose(fp);

}

void exportar_dados_clientes_txt(no_cliente_t *lista)
{
    FILE *fp = NULL;

    fp = fopen(CLIENTES_TXT, "w");

    if (!fp) return;

    while (lista) {
        mostrar_dados_cliente(lista->cliente, fp);
        lista = lista->prox;
    }

    fclose(fp);
}

void exportar_dados_clientes_html(no_cliente_t *lista)
{
    FILE *fp = NULL;

    fp = fopen(CLIENTES_HTML, "w");

    if (!fp) return;

    fprintf(fp, "<html>\n");
    fprintf(fp, "<head><meta charset=\"UTF-8\"></head>\n");
    fprintf(fp, "<body>\n");
    fprintf(fp, "<table border=\"1\">\n");

    fprintf(fp, "<thead>\n");
    fprintf(fp, "<tr>");
    fprintf(fp, "<th>ID</th>");
    fprintf(fp, "<th>Nome</th>");
    fprintf(fp, "<th>Telefone</th>");
    fprintf(fp, "<th>Status</th>");
    fprintf(fp, "</tr>\n");
    fprintf(fp, "</thead>\n");

    fprintf(fp, "<tbody>\n");

    while (lista) {

        fprintf(fp, "<tr>");

        fprintf(fp, "<td>%hhu</td>", lista->cliente.id);
        fprintf(fp, "<td>%s</td>", lista->cliente.nome);
        fprintf(fp, "<td>%s</td>", lista->cliente.telefone);
        fprintf(fp, "<td>%s</td>", mostrar_status(lista->cliente));

        fprintf(fp, "</tr>\n");

        lista = lista->prox;
    }

    fprintf(fp, "</tbody>\n");
    fprintf(fp, "</table>\n");
    fprintf(fp, "</body>\n");
    fprintf(fp, "</html>\n");

    fclose(fp);

}

void exportar_dados_vendas_csv(no_venda_t *lista)
{
    FILE *fp = NULL;

    fp = fopen(VENDAS_CSV, "w");

    if (!fp) return;

    fprintf(fp, "ID Venda; ID Cliente; ID Peixe; Quantidade; Valor total\n");

    while (lista) {
        fprintf(fp, "%hhu;", lista->venda.id);
        fprintf(fp, "%hhu;", lista->venda.id_cliente);
        fprintf(fp, "%hhu;", lista->venda.id_peixe);
        fprintf(fp, "%.2f;", lista->venda.quantidade);
        fprintf(fp, "%.2f;", lista->venda.custo);

        lista = lista->prox;
    }

    fclose(fp);

}

void exportar_dados_vendas_txt(no_venda_t *lista)
{
    FILE *fp = NULL;

    fp = fopen(VENDAS_TXT, "w");

    if (!fp) return;

    while (lista) {
        mostrar_dados_venda(lista->venda, fp);
        lista = lista->prox;
    }

    fclose(fp);
}

void exportar_dados_vendas_html(no_venda_t *lista)
{
    FILE *fp = NULL;

    fp = fopen(VENDAS_HTML, "w");

    if (!fp) return;

    fprintf(fp, "<html>\n");
    fprintf(fp, "<head><meta charset=\"UTF-8\"></head>\n");
    fprintf(fp, "<body>\n");
    fprintf(fp, "<table border=\"1\">\n");

    fprintf(fp, "<thead>\n");
    fprintf(fp, "<tr>");
    fprintf(fp, "<th>ID</th>");
    fprintf(fp, "<th>ID Cliente</th>");
    fprintf(fp, "<th>ID Peixe</th>");
    fprintf(fp, "<th>Quantidade</th>");
    fprintf(fp, "<th>Valor</th>");
    fprintf(fp, "</tr>\n");
    fprintf(fp, "</thead>\n");

    fprintf(fp, "<tbody>\n");

    while (lista) {

        fprintf(fp, "<tr>");

        fprintf(fp, "<td>%hhu</td>", lista->venda.id);
        fprintf(fp, "<td>%hhu</td>", lista->venda.id_cliente);
        fprintf(fp, "<td>%hhu</td>", lista->venda.id_peixe);
        fprintf(fp, "<td>%.2f</td>", lista->venda.quantidade);
        fprintf(fp, "<td>%.2f</td>", lista->venda.custo);

        fprintf(fp, "</tr>\n");

        lista = lista->prox;
    }

    fprintf(fp, "</tbody>\n");
    fprintf(fp, "</table>\n");
    fprintf(fp, "</body>\n");
    fprintf(fp, "</html>\n");

    fclose(fp);

}
