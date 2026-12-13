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

typedef struct {
    char cpf[ALUNO_CPF_TAM]; 
    char nomeCompleto[ALUNO_NOME_TAM];
    char dataNascimento[ALUNO_DATA_TAM];
    char telefone[ALUNO_TELEFONE_TAM];
    char email[ALUNO_EMAIL_TAM];
    char cep[ALUNO_CEP_TAM];
    char numero[ALUNO_NUMERO_TAM];
} Aluno;

typedef struct {
    Aluno *dados;       
    size_t quantidade;  
    size_t capacidade; 
} ListaAluno;

typedef void (*AlunoVisitante)(const Aluno *aluno, void *contexto);


ListaAluno *aluno_criar(void);

void aluno_destruir(ListaAluno *lista);

bool aluno_inserir(ListaAluno *lista, const Aluno *aluno);

bool aluno_remover(ListaAluno *lista, const char *cpf);

const Aluno *aluno_buscar_cpf(const ListaAluno *lista, const char *cpf);

bool aluno_atualizar(ListaAluno *lista, const char *cpf, const Aluno *novosDados);

void aluno_listar(const ListaAluno *lista, AlunoVisitante visitante, void *contexto);

size_t aluno_quantidade(const ListaAluno *lista);

#endif
