#ifndef CURSO_H
#define CURSO_H

#include <stdbool.h>
#include <stddef.h>

#define CURSO_NOME_TAM       51
#define CURSO_DESCRICAO_TAM  1001
#define CURSO_NIVEL_TAM      21
#define CURSO_SITUACAO_TAM   21

typedef struct {
    int idCurso;                        
    char nome[CURSO_NOME_TAM];
    char descricao[CURSO_DESCRICAO_TAM];
    int cargaHoraria;                   
    char nivelDificuldade[CURSO_NIVEL_TAM];
    char situacao[CURSO_SITUACAO_TAM];
} Curso;

typedef struct {
    Curso *dados;
    size_t quantidade;
    size_t capacidade;
} ListaCurso;

typedef void (*CursoVisitante)(const Curso *curso, void *contexto);

ListaCurso *curso_criar(void);

void curso_destruir(ListaCurso *lista);

bool curso_inserir(ListaCurso *lista, const Curso *curso);

bool curso_remover(ListaCurso *lista, int idCurso);

const Curso *curso_buscar_id(const ListaCurso *lista, int idCurso);

bool curso_atualizar(ListaCurso *lista, int idCurso, const Curso *novosDados);

void curso_listar(const ListaCurso *lista, CursoVisitante visitante, void *contexto);

size_t curso_quantidade(const ListaCurso *lista);

#endif
