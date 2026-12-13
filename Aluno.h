#ifndef ALUNO_H
#define ALUNO_H

#include <stdbool.h>
#include <stddef.h>

#define ALUNO_CPF_TAM       12
#define ALUNO_NOME_TAM      101
#define ALUNO_DATA_TAM      11
#define ALUNO_TELEFONE_TAM  16
#define ALUNO_EMAIL_TAM     101
#define ALUNO_CEP_TAM       10
#define ALUNO_NUMERO_TAM    8

/* Registro correspondente à entidade/tabela Aluno do banco EscolaMusica. */
typedef struct {
    char cpf[ALUNO_CPF_TAM];             /* Chave primária: CPF */
    char nomeCompleto[ALUNO_NOME_TAM];
    char dataNascimento[ALUNO_DATA_TAM]; /* Formato YYYY-MM-DD */
    char telefone[ALUNO_TELEFONE_TAM];
    char email[ALUNO_EMAIL_TAM];
    char cep[ALUNO_CEP_TAM];
    char numero[ALUNO_NUMERO_TAM];       /* Número da casa */
} Aluno;

typedef struct {
    Aluno *dados;        /* Vetor dinâmico de alunos */
    size_t quantidade;   /* Registros ocupados */
    size_t capacidade;   /* Espaço alocado */
} ListaAluno;

typedef void (*AlunoVisitante)(const Aluno *aluno, void *contexto);

/* Cria uma lista vazia; retorna NULL se não houver memória. */
ListaAluno *aluno_criar(void);
/* Libera o vetor e a lista; parâmetro: lista; não retorna valor. */
void aluno_destruir(ListaAluno *lista);
/* Insere aluno no final; parâmetros: lista e registro; retorna false se CPF duplicado ou falha. */
bool aluno_inserir(ListaAluno *lista, const Aluno *aluno);
/* Remove pelo CPF; parâmetros: lista e CPF; retorna true se removeu. */
bool aluno_remover(ListaAluno *lista, const char *cpf);
/* Busca pelo CPF; parâmetros: lista e CPF; retorna ponteiro constante ou NULL. */
const Aluno *aluno_buscar_cpf(const ListaAluno *lista, const char *cpf);
/* Atualiza os dados do CPF informado; retorna true se encontrou e atualizou. */
bool aluno_atualizar(ListaAluno *lista, const char *cpf, const Aluno *novosDados);
/* Visita todos os registros; parâmetros: lista, função visitante e contexto. */
void aluno_listar(const ListaAluno *lista, AlunoVisitante visitante, void *contexto);
/* Retorna a quantidade de alunos; parâmetro: lista. */
size_t aluno_quantidade(const ListaAluno *lista);

#endif
