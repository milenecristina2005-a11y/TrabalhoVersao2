#include "Aluno.h"
#include <stdlib.h>
#include <string.h>

#define CAPACIDADE_INICIAL 4

/* Função auxiliar interna para garantir espaço no vetor dinâmico */
static bool aluno_garantir_capacidade(ListaAluno *lista) {
    if (lista->quantidade < lista->capacidade) {
        return true;
    }

    size_t novaCapacidade = (lista->capacidade == 0) ? CAPACIDADE_INICIAL : lista->capacidade * 2;
    Aluno *novoVetor = (Aluno *)realloc(lista->dados, novaCapacidade * sizeof(Aluno));
    if (novoVetor == NULL) {
        return false; /* Falha de realocação; preserva dados originais */
    }

    lista->dados = novoVetor;
    lista->capacidade = novaCapacidade;
    return true;
}

/* Função auxiliar interna para localizar o índice de um CPF no vetor */
static bool aluno_encontrar_indice(const ListaAluno *lista, const char *cpf, size_t *indiceOut) {
    if (lista == NULL || cpf == NULL || cpf[0] == '\0') {
        return false;
    }

    for (size_t i = 0; i < lista->quantidade; i++) {
        if (strcmp(lista->dados[i].cpf, cpf) == 0) {
            if (indiceOut != NULL) {
                *indiceOut = i;
            }
            return true;
        }
    }
    return false;
}

ListaAluno *aluno_criar(void) {
    ListaAluno *lista = (ListaAluno *)malloc(sizeof(ListaAluno));
    if (lista == NULL) {
        return NULL;
    }

    lista->dados = (Aluno *)malloc(CAPACIDADE_INICIAL * sizeof(Aluno));
    if (lista->dados == NULL) {
        free(lista);
        return NULL;
    }

    lista->quantidade = 0;
    lista->capacidade = CAPACIDADE_INICIAL;
    return lista;
}

void aluno_destruir(ListaAluno *lista) {
    if (lista == NULL) {
        return;
    }
    free(lista->dados);
    lista->dados = NULL;
    lista->quantidade = 0;
    lista->capacidade = 0;
    free(lista);
}

bool aluno_inserir(ListaAluno *lista, const Aluno *aluno) {
    /* Validação de parâmetros e chave primária obrigatória */
    if (lista == NULL || aluno == NULL || aluno->cpf[0] == '\0') {
        return false;
    }

    /* Impede inserção de CPF duplicado */
    if (aluno_encontrar_indice(lista, aluno->cpf, NULL)) {
        return false;
    }

    if (!aluno_garantir_capacidade(lista)) {
        return false;
    }

    lista->dados[lista->quantidade] = *aluno;
    lista->quantidade++;
    return true;
}

bool aluno_remover(ListaAluno *lista, const char *cpf) {
    if (lista == NULL || lista->quantidade == 0 || cpf == NULL || cpf[0] == '\0') {
        return false;
    }

    size_t indice = 0;
    if (!aluno_encontrar_indice(lista, cpf, &indice)) {
        return false; /* Elemento não encontrado */
    }

    /* Desloca os elementos posteriores uma posição à esquerda para manter contiguidade */
    for (size_t i = indice; i + 1 < lista->quantidade; i++) {
        lista->dados[i] = lista->dados[i + 1];
    }

    lista->quantidade--;
    return true;
}

const Aluno *aluno_buscar_cpf(const ListaAluno *lista, const char *cpf) {
    size_t indice = 0;
    if (!aluno_encontrar_indice(lista, cpf, &indice)) {
        return NULL;
    }
    return &lista->dados[indice];
}

bool aluno_atualizar(ListaAluno *lista, const char *cpf, const Aluno *novosDados) {
    if (lista == NULL || lista->quantidade == 0 || cpf == NULL || novosDados == NULL) {
        return false;
    }

    size_t indice = 0;
    if (!aluno_encontrar_indice(lista, cpf, &indice)) {
        return false;
    }

    /* Se o CPF foi alterado, verifica se o novo CPF já não pertence a outro registro */
    if (novosDados->cpf[0] == '\0') {
        return false;
    }
    if (strcmp(cpf, novosDados->cpf) != 0 &&
        aluno_encontrar_indice(lista, novosDados->cpf, NULL)) {
        return false;
    }

    lista->dados[indice] = *novosDados;
    return true;
}

void aluno_listar(const ListaAluno *lista, AlunoVisitante visitante, void *contexto) {
    if (lista == NULL || visitante == NULL) {
        return;
    }

    for (size_t i = 0; i < lista->quantidade; i++) {
        visitante(&lista->dados[i], contexto);
    }
}

size_t aluno_quantidade(const ListaAluno *lista) {
    if (lista == NULL) {
        return 0;
    }
    return lista->quantidade;
}
