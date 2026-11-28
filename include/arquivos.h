#ifndef ARQUIVOS_H
#define ARQUIVOS_H

#include "tipos.h"

void salvar_dados_peixes(no_peixe_t *peixe);
void salvar_dados_clientes(no_cliente_t *cliente);
void salvar_dados_vendas(no_venda_t *venda);

void ler_dados_peixes(controle_lista_peixes_t *controle);
void ler_dados_clientes(controle_lista_clientes_t *controle);
void ler_dados_vendas(controle_lista_vendas_t *controle);

void exportar_dados_peixes_csv(no_peixe_t *lista);
void exportar_dados_peixes_txt(no_peixe_t *lista);
void exportar_dados_peixes_html(no_peixe_t *lista);

void exportar_dados_clientes_csv(no_cliente_t *lista);
void exportar_dados_clientes_txt(no_cliente_t *lista);
void exportar_dados_clientes_html(no_cliente_t *lista);

void exportar_dados_vendas_csv(no_venda_t *lista);
void exportar_dados_vendas_txt(no_venda_t *lista);
void exportar_dados_vendas_html(no_venda_t *lista);

#endif