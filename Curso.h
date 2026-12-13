#ifndef CURSO_H
#define CURSO_H

#include <stdbool.h>
#include <stddef.h>

#define CURSO_NOME_TAM       51
#define CURSO_DESCRICAO_TAM  1001
#define CURSO_NIVEL_TAM      21
#define CURSO_SITUACAO_TAM   21

/* Registro correspondente à entidade/tabela Curso do banco EscolaMusica. */
typedef struct {
    int idCurso;                         /* Chave primária */
    char nome[CURSO_NOME_TAM];
    char descricao[CURSO_DESCRICAO_TAM];
    int cargaHoraria;                    /* Em horas */
    char nivelDificuldade[CURSO_NIVEL_TAM];
    char situacao[CURSO_SITUACAO_TAM];
} Curso;

typedef struct {
    Curso *dados;
    size_t quantidade;
    size_t capacidade;
} ListaCurso;

typedef void (*CursoVisitante)(const Curso *curso, void *contexto);

/* Cria uma lista vazia; retorna NULL se não houver memória. */
ListaCurso *curso_criar(void);
/* Libera a lista e seu vetor; parâmetro: lista; não retorna valor. */
void curso_destruir(ListaCurso *lista);
/* Insere curso no final; retorna false se ID duplicado ou falha de memória. */
bool curso_inserir(ListaCurso *lista, const Curso *curso);
/* Remove pelo ID_Curso; retorna true se removeu. */
bool curso_remover(ListaCurso *lista, int idCurso);
/* Busca pelo ID_Curso; retorna ponteiro constante ou NULL. */
const Curso *curso_buscar_id(const ListaCurso *lista, int idCurso);
/* Atualiza o curso identificado; retorna true se encontrou e atualizou. */
bool curso_atualizar(ListaCurso *lista, int idCurso, const Curso *novosDados);
/* Visita todos os cursos; parâmetros: lista, visitante e contexto. */
void curso_listar(const ListaCurso *lista, CursoVisitante visitante, void *contexto);
/* Retorna a quantidade de cursos cadastrados. */
size_t curso_quantidade(const ListaCurso *lista);

#endif
