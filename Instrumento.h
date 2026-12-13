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

/* Registro correspondente à entidade/tabela Instrumento do banco EscolaMusica. */
typedef struct {
    char numIdentificacao[INSTRUMENTO_ID_TAM]; /* Chave primária */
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

/* Cria uma lista vazia; retorna NULL se não houver memória. */
ListaInstrumento *instrumento_criar(void);
/* Libera a lista e seu vetor; parâmetro: lista; não retorna valor. */
void instrumento_destruir(ListaInstrumento *lista);
/* Insere no final; retorna false se identificação duplicada ou falha. */
bool instrumento_inserir(ListaInstrumento *lista, const Instrumento *instrumento);
/* Remove pela identificação; retorna true se removeu. */
bool instrumento_remover(ListaInstrumento *lista, const char *numIdentificacao);
/* Busca pela identificação; retorna ponteiro constante ou NULL. */
const Instrumento *instrumento_buscar_id(const ListaInstrumento *lista, const char *numIdentificacao);
/* Atualiza o registro identificado; retorna true se encontrou e atualizou. */
bool instrumento_atualizar(ListaInstrumento *lista, const char *numIdentificacao,
                           const Instrumento *novosDados);
/* Visita todos os instrumentos; parâmetros: lista, visitante e contexto. */
void instrumento_listar(const ListaInstrumento *lista, InstrumentoVisitante visitante,
                        void *contexto);
/* Retorna a quantidade de instrumentos cadastrados. */
size_t instrumento_quantidade(const ListaInstrumento *lista);

#endif
