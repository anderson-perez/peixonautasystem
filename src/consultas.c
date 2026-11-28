#include "../include/consultas.h"
#include <string.h>

no_cliente_t *localizar_cliente_por_nome(char *nome, no_cliente_t *lista)
{
    for (lista; lista != NULL; lista = lista->prox) {
        if (!strcmp(nome, lista->cliente.nome)) return lista; // Cliente encontrado
    }

    return NULL;    // Cliente não encontrado
}