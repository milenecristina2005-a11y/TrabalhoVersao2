#ifndef INSTRUMENTO_H
#define INSTRUMENTO_H

#include <stdbool.h>
#include <stddef.h>

#define INSTRUMENTO_ID_TAM       31
#define INSTRUMENTO_NOME_TAM     51
#define INSTRUMENTO_MARCA_TAM    51
#define INSTRUMENTO_MODELO_TAM   51
#define INSTRUMENTO_ESTADO_TAM   31
#define INSTRUMENTO_SITUACAO_TAM 21

typedef struct {
    char numIdentificacao[INSTRUMENTO_ID_TAM];
    char nome[INSTRUMENTO_NOME_TAM];
    char marca[INSTRUMENTO_MARCA_TAM];
    char modelo[INSTRUMENTO_MODELO_TAM];
    char estadoConservacao[INSTRUMENTO_ESTADO_TAM];
    char situacao[INSTRUMENTO_SITUACAO_TAM];
} Instrumento;

typedef struct {
    Instrumento *dados;
    size_t quantidade;
    size_t capacidade;
} ListaInstrumento;

typedef void (*InstrumentoVisitante)(const Instrumento *instrumento, void *contexto);

ListaInstrumento *instrumento_criar(void);

void instrumento_destruir(ListaInstrumento *lista);

bool instrumento_inserir(ListaInstrumento *lista, const Instrumento *instrumento);

bool instrumento_remover(ListaInstrumento *lista, const char *numIdentificacao);

const Instrumento *instrumento_buscar_id(const ListaInstrumento *lista, const char *numIdentificacao);

bool instrumento_atualizar(ListaInstrumento *lista, const char *numIdentificacao,
                           const Instrumento *novosDados);

void instrumento_listar(const ListaInstrumento *lista, InstrumentoVisitante visitante,
                        void *contexto);

size_t instrumento_quantidade(const ListaInstrumento *lista);

#endif
