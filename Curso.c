#include "Curso.h"
#include <stdlib.h>
#include <string.h>

#define CAPACIDADE_INICIAL 4

/* Função auxiliar interna para dobrar a capacidade do vetor dinâmico quando cheio */
static bool curso_garantir_capacidade(ListaCurso *lista) {
    if (lista->quantidade < lista->capacidade) {
        return true;
    }

    size_t novaCapacidade = (lista->capacidade == 0) ? CAPACIDADE_INICIAL : lista->capacidade * 2;
    Curso *novoVetor = (Curso *)realloc(lista->dados, novaCapacidade * sizeof(Curso));
    if (novoVetor == NULL) {
        return false;
    }

    lista->dados = novoVetor;
    lista->capacidade = novaCapacidade;
    return true;
}

/* Função auxiliar interna para localizar o índice de um curso pelo idCurso */
static bool curso_encontrar_indice(const ListaCurso *lista, int idCurso, size_t *indiceOut) {
    if (lista == NULL || idCurso <= 0) {
        return false;
    }

    for (size_t i = 0; i < lista->quantidade; i++) {
        if (lista->dados[i].idCurso == idCurso) {
            if (indiceOut != NULL) {
                *indiceOut = i;
            }
            return true;
        }
    }
    return false;
}

ListaCurso *curso_criar(void) {
    ListaCurso *lista = (ListaCurso *)malloc(sizeof(ListaCurso));
    if (lista == NULL) {
        return NULL;
    }

    lista->dados = (Curso *)malloc(CAPACIDADE_INICIAL * sizeof(Curso));
    if (lista->dados == NULL) {
        free(lista);
        return NULL;
    }

    lista->quantidade = 0;
    lista->capacidade = CAPACIDADE_INICIAL;
    return lista;
}

void curso_destruir(ListaCurso *lista) {
    if (lista == NULL) {
        return;
    }
    free(lista->dados);
    lista->dados = NULL;
    lista->quantidade = 0;
    lista->capacidade = 0;
    free(lista);
}

bool curso_inserir(ListaCurso *lista, const Curso *curso) {
    /* Validação de parâmetros e chave primária positiva */
    if (lista == NULL || curso == NULL || curso->idCurso <= 0 || curso->nome[0] == '\0') {
        return false;
    }

    /* Impede duplicidade de ID_Curso */
    if (curso_encontrar_indice(lista, curso->idCurso, NULL)) {
        return false;
    }

    if (!curso_garantir_capacidade(lista)) {
        return false;
    }

    lista->dados[lista->quantidade] = *curso;
    lista->quantidade++;
    return true;
}

bool curso_remover(ListaCurso *lista, int idCurso) {
    if (lista == NULL || lista->quantidade == 0 || idCurso <= 0) {
        return false;
    }

    size_t indice = 0;
    if (!curso_encontrar_indice(lista, idCurso, &indice)) {
        return false;
    }

    /* Desloca os elementos à direita para preencher a lacuna */
    for (size_t i = indice; i + 1 < lista->quantidade; i++) {
        lista->dados[i] = lista->dados[i + 1];
    }

    lista->quantidade--;
    return true;
}

const Curso *curso_buscar_id(const ListaCurso *lista, int idCurso) {
    size_t indice = 0;
    if (!curso_encontrar_indice(lista, idCurso, &indice)) {
        return NULL;
    }
    return &lista->dados[indice];
}

bool curso_atualizar(ListaCurso *lista, int idCurso, const Curso *novosDados) {
    if (lista == NULL || lista->quantidade == 0 || idCurso <= 0 || novosDados == NULL) {
        return false;
    }

    size_t indice = 0;
    if (!curso_encontrar_indice(lista, idCurso, &indice)) {
        return false;
    }

    if (novosDados->idCurso <= 0 || novosDados->nome[0] == '\0') {
        return false;
    }

    /* Impede colisão caso o ID seja modificado para um ID já existente */
    if (idCurso != novosDados->idCurso &&
        curso_encontrar_indice(lista, novosDados->idCurso, NULL)) {
        return false;
    }

    lista->dados[indice] = *novosDados;
    return true;
}

void curso_listar(const ListaCurso *lista, CursoVisitante visitante, void *contexto) {
    if (lista == NULL || visitante == NULL) {
        return;
    }

    for (size_t i = 0; i < lista->quantidade; i++) {
        visitante(&lista->dados[i], contexto);
    }
}

size_t curso_quantidade(const ListaCurso *lista) {
    if (lista == NULL) {
        return 0;
    }
    return lista->quantidade;
}
