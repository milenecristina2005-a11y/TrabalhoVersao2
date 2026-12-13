#include "Instrumento.h"
#include <stdlib.h>
#include <string.h>

#define CAPACIDADE_INICIAL 4

/* Função auxiliar interna para expandir a capacidade do vetor dinâmico (fator 2x) */
static bool instrumento_garantir_capacidade(ListaInstrumento *lista) {
    if (lista->quantidade < lista->capacidade) {
        return true;
    }

    size_t novaCapacidade = (lista->capacidade == 0) ? CAPACIDADE_INICIAL : lista->capacidade * 2;
    Instrumento *novoVetor = (Instrumento *)realloc(lista->dados, novaCapacidade * sizeof(Instrumento));
    if (novoVetor == NULL) {
        return false;
    }

    lista->dados = novoVetor;
    lista->capacidade = novaCapacidade;
    return true;
}

/* Função auxiliar interna para busca sequencial pela chave primária numIdentificacao */
static bool instrumento_encontrar_indice(const ListaInstrumento *lista,
                                         const char *numIdentificacao,
                                         size_t *indiceOut) {
    if (lista == NULL || numIdentificacao == NULL || numIdentificacao[0] == '\0') {
        return false;
    }

    for (size_t i = 0; i < lista->quantidade; i++) {
        if (strcmp(lista->dados[i].numIdentificacao, numIdentificacao) == 0) {
            if (indiceOut != NULL) {
                *indiceOut = i;
            }
            return true;
        }
    }
    return false;
}

ListaInstrumento *instrumento_criar(void) {
    ListaInstrumento *lista = (ListaInstrumento *)malloc(sizeof(ListaInstrumento));
    if (lista == NULL) {
        return NULL;
    }

    lista->dados = (Instrumento *)malloc(CAPACIDADE_INICIAL * sizeof(Instrumento));
    if (lista->dados == NULL) {
        free(lista);
        return NULL;
    }

    lista->quantidade = 0;
    lista->capacidade = CAPACIDADE_INICIAL;
    return lista;
}

void instrumento_destruir(ListaInstrumento *lista) {
    if (lista == NULL) {
        return;
    }
    free(lista->dados);
    lista->dados = NULL;
    lista->quantidade = 0;
    lista->capacidade = 0;
    free(lista);
}

bool instrumento_inserir(ListaInstrumento *lista, const Instrumento *instrumento) {
    /* Valida ponteiros e chave primária não vazia */
    if (lista == NULL || instrumento == NULL || instrumento->numIdentificacao[0] == '\0') {
        return false;
    }

    /* Garante unicidade da chave primária (tombamento/série) */
    if (instrumento_encontrar_indice(lista, instrumento->numIdentificacao, NULL)) {
        return false;
    }

    if (!instrumento_garantir_capacidade(lista)) {
        return false;
    }

    /* Inserção no final em O(1) amortizado */
    lista->dados[lista->quantidade] = *instrumento;
    lista->quantidade++;
    return true;
}

bool instrumento_remover(ListaInstrumento *lista, const char *numIdentificacao) {
    if (lista == NULL || lista->quantidade == 0 ||
        numIdentificacao == NULL || numIdentificacao[0] == '\0') {
        return false;
    }

    size_t indice = 0;
    if (!instrumento_encontrar_indice(lista, numIdentificacao, &indice)) {
        return false;
    }

    /* Desloca os registros subsequentes uma posição para trás */
    for (size_t i = indice; i + 1 < lista->quantidade; i++) {
        lista->dados[i] = lista->dados[i + 1];
    }

    lista->quantidade--;
    return true;
}

const Instrumento *instrumento_buscar_id(const ListaInstrumento *lista,
                                         const char *numIdentificacao) {
    size_t indice = 0;
    if (!instrumento_encontrar_indice(lista, numIdentificacao, &indice)) {
        return NULL;
    }
    return &lista->dados[indice];
}

bool instrumento_atualizar(ListaInstrumento *lista, const char *numIdentificacao,
                           const Instrumento *novosDados) {
    if (lista == NULL || lista->quantidade == 0 ||
        numIdentificacao == NULL || novosDados == NULL) {
        return false;
    }

    size_t indice = 0;
    if (!instrumento_encontrar_indice(lista, numIdentificacao, &indice)) {
        return false;
    }

    if (novosDados->numIdentificacao[0] == '\0') {
        return false;
    }

    /* Evita conflito caso o número de identificação tenha sido alterado */
    if (strcmp(numIdentificacao, novosDados->numIdentificacao) != 0 &&
        instrumento_encontrar_indice(lista, novosDados->numIdentificacao, NULL)) {
        return false;
    }

    lista->dados[indice] = *novosDados;
    return true;
}

void instrumento_listar(const ListaInstrumento *lista, InstrumentoVisitante visitante,
                        void *contexto) {
    if (lista == NULL || visitante == NULL) {
        return;
    }

    for (size_t i = 0; i < lista->quantidade; i++) {
        visitante(&lista->dados[i], contexto);
    }
}

size_t instrumento_quantidade(const ListaInstrumento *lista) {
    if (lista == NULL) {
        return 0;
    }
    return lista->quantidade;
}
