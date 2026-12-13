#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include "Aluno.h"
#include "Curso.h"
#include "Instrumento.h"

/* ============================================================================
 * FUNÇÕES AUXILIARES DE ENTRADA SEGURA
 * ============================================================================ */

static void limpar_buffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

static void ler_string(const char *prompt, char *destino, size_t tamanho) {
    printf("%s", prompt);
    if (fgets(destino, (int)tamanho, stdin) != NULL) {
        size_t len = strlen(destino);
        if (len > 0 && destino[len - 1] == '\n') {
            destino[len - 1] = '\0';
        } else {
            limpar_buffer();
        }
    } else if (tamanho > 0) {
        destino[0] = '\0';
    }
}

static int ler_inteiro(const char *prompt) {
    char buffer[64];
    char *fim = NULL;
    while (1) {
        ler_string(prompt, buffer, sizeof(buffer));
        if (buffer[0] == '\0') {
            printf("  [!] Entrada vazia. Digite um numero inteiro valido.\n");
            continue;
        }
        long valor = strtol(buffer, &fim, 10);
        if (*fim == '\0') {
            return (int)valor;
        }
        printf("  [!] Valor invalido. Digite apenas numeros inteiros.\n");
    }
}

/* ============================================================================
 * CALLBACKS VISITANTES PARA LISTAGEM (PADRÃO VISITOR DO .h)
 * ============================================================================ */

static void imprimir_aluno(const Aluno *a, void *contexto) {
    size_t *contador = (size_t *)contexto;
    (*contador)++;
    printf("  [%zu] CPF: %s | Nome: %s | Nasc.: %s\n",
           *contador, a->cpf, a->nomeCompleto, a->dataNascimento);
    printf("      Tel: %s | Email: %s | CEP: %s, N. %s\n",
           a->telefone, a->email, a->cep, a->numero);
}

static void imprimir_curso(const Curso *c, void *contexto) {
    size_t *contador = (size_t *)contexto;
    (*contador)++;
    printf("  [%zu] ID: %d | Curso: %s | Nivel: %s | Carga: %dh | Status: %s\n",
           *contador, c->idCurso, c->nome, c->nivelDificuldade, c->cargaHoraria, c->situacao);
    printf("      Descricao: %s\n", c->descricao);
}

static void imprimir_instrumento(const Instrumento *inst, void *contexto) {
    size_t *contador = (size_t *)contexto;
    (*contador)++;
    printf("  [%zu] Tombamento: %s | %s (%s - %s)\n",
           *contador, inst->numIdentificacao, inst->nome, inst->marca, inst->modelo);
    printf("      Estado: %s | Situacao: %s\n",
           inst->estadoConservacao, inst->situacao);
}

/* ============================================================================
 * CARGA INICIAL DE DADOS REALISTAS DA ESCOLA DE MÚSICA
 * ============================================================================ */

static void carregar_dados_iniciais(ListaAluno *alunos,
                                    ListaCurso *cursos,
                                    ListaInstrumento *instrumentos) {
    Aluno a1 = {"12345678901", "Ana Clara Oliveira", "2004-05-14",
                "(31) 99812-3344", "ana.oliveira@email.com", "30140-071", "420"};
    Aluno a2 = {"98765432100", "Lucas Henrique Costa", "2001-11-23",
                "(31) 99745-8810", "lucas.costa@email.com", "33805-000", "115"};
    Aluno a3 = {"45678912309", "Mariana Souza Lima", "2006-02-08",
                "(31) 99601-2299", "mariana.lima@email.com", "30130-170", "88"};

    aluno_inserir(alunos, &a1);
    aluno_inserir(alunos, &a2);
    aluno_inserir(alunos, &a3);

    Curso c1 = {101, "Violao Popular",
                "Tecnicas de dedilhado, batidas ritmicas e leitura de cifras.",
                60, "Iniciante", "Ativo"};
    Curso c2 = {102, "Piano Classico",
                "Leitura de partitura em claves de Sol e Fa, escalas e repertorio erudito.",
                120, "Intermediario", "Ativo"};
    Curso c3 = {103, "Flauta Transversal",
                "Embocadura, respiracao diafragmatica e pratica em conjunto.",
                80, "Iniciante", "Ativo"};

    curso_inserir(cursos, &c1);
    curso_inserir(cursos, &c2);
    curso_inserir(cursos, &c3);

    Instrumento i1 = {"TOMB-001", "Violao Aco", "Yamaha", "F310", "Novo", "Disponivel"};
    Instrumento i2 = {"TOMB-002", "Flauta Transversal", "Yamaha", "YFL-222", "Usado", "Emprestado"};
    Instrumento i3 = {"TOMB-003", "Teclado Digital", "Casio", "CT-X700", "Novo", "Disponivel"};
    Instrumento i4 = {"TOMB-004", "Violino 4/4", "Eagle", "VE441", "Manutencao", "Disponivel"};

    instrumento_inserir(instrumentos, &i1);
    instrumento_inserir(instrumentos, &i2);
    instrumento_inserir(instrumentos, &i3);
    instrumento_inserir(instrumentos, &i4);
}

/* ============================================================================
 * SUBMENU: GERENCIAMENTO DE ALUNOS
 * ============================================================================ */

static void menu_alunos(ListaAluno *lista) {
    int opcao;
    do {
        printf("\n--- GESTAO DE ALUNOS (Total cadastrado: %zu) ---\n", aluno_quantidade(lista));
        printf("1. Cadastrar novo aluno\n");
        printf("2. Buscar aluno por CPF\n");
        printf("3. Atualizar dados de aluno\n");
        printf("4. Remover aluno por CPF\n");
        printf("5. Listar todos os alunos\n");
        printf("0. Voltar ao menu principal\n");
        opcao = ler_inteiro("Escolha uma opcao: ");

        if (opcao == 1) {
            Aluno novo;
            memset(&novo, 0, sizeof(Aluno));
            ler_string("CPF (11 digitos, apenas numeros): ", novo.cpf, sizeof(novo.cpf));
            ler_string("Nome completo: ", novo.nomeCompleto, sizeof(novo.nomeCompleto));
            ler_string("Data de nascimento (YYYY-MM-DD): ", novo.dataNascimento, sizeof(novo.dataNascimento));
            ler_string("Telefone: ", novo.telefone, sizeof(novo.telefone));
            ler_string("E-mail: ", novo.email, sizeof(novo.email));
            ler_string("CEP: ", novo.cep, sizeof(novo.cep));
            ler_string("Numero da residencia: ", novo.numero, sizeof(novo.numero));

            if (aluno_inserir(lista, &novo)) {
                printf("  [OK] Aluno '%s' cadastrado com sucesso!\n", novo.nomeCompleto);
            } else {
                printf("  [ERRO] Nao foi possivel cadastrar (CPF vazio, ja existente ou falha de memoria).\n");
            }
        } else if (opcao == 2) {
            if (aluno_quantidade(lista) == 0) {
                printf("  [AVISO] Nenhum aluno cadastrado no sistema.\n");
                continue;
            }
            char cpf[ALUNO_CPF_TAM];
            ler_string("Informe o CPF para busca: ", cpf, sizeof(cpf));
            const Aluno *encontrado = aluno_buscar_cpf(lista, cpf);
            if (encontrado != NULL) {
                size_t idx = 0;
                printf("  [OK] Registro localizado:\n");
                imprimir_aluno(encontrado, &idx);
            } else {
                printf("  [ERRO] Aluno com CPF '%s' nao encontrado.\n", cpf);
            }
        } else if (opcao == 3) {
            if (aluno_quantidade(lista) == 0) {
                printf("  [AVISO] Lista de alunos vazia.\n");
                continue;
            }
            char cpf[ALUNO_CPF_TAM];
            ler_string("CPF do aluno a atualizar: ", cpf, sizeof(cpf));
            const Aluno *atual = aluno_buscar_cpf(lista, cpf);
            if (atual == NULL) {
                printf("  [ERRO] Aluno com CPF '%s' nao encontrado.\n", cpf);
                continue;
            }
            Aluno editado = *atual;
            printf("Atualizando '%s' (mantenha o mesmo CPF '%s'):\n", atual->nomeCompleto, atual->cpf);
            ler_string("Novo nome completo: ", editado.nomeCompleto, sizeof(editado.nomeCompleto));
            ler_string("Nova data de nascimento (YYYY-MM-DD): ", editado.dataNascimento, sizeof(editado.dataNascimento));
            ler_string("Novo telefone: ", editado.telefone, sizeof(editado.telefone));
            ler_string("Novo e-mail: ", editado.email, sizeof(editado.email));
            ler_string("Novo CEP: ", editado.cep, sizeof(editado.cep));
            ler_string("Novo numero: ", editado.numero, sizeof(editado.numero));

            if (aluno_atualizar(lista, cpf, &editado)) {
                printf("  [OK] Cadastro atualizado com sucesso!\n");
            } else {
                printf("  [ERRO] Falha ao atualizar o cadastro.\n");
            }
        } else if (opcao == 4) {
            if (aluno_quantidade(lista) == 0) {
                printf("  [AVISO] Lista de alunos vazia. Nada para remover.\n");
                continue;
            }
            char cpf[ALUNO_CPF_TAM];
            ler_string("CPF do aluno a remover: ", cpf, sizeof(cpf));
            if (aluno_remover(lista, cpf)) {
                printf("  [OK] Aluno removido com sucesso!\n");
            } else {
                printf("  [ERRO] Aluno com CPF '%s' nao encontrado.\n", cpf);
            }
        } else if (opcao == 5) {
            if (aluno_quantidade(lista) == 0) {
                printf("  [AVISO] Nenhum aluno cadastrado.\n");
            } else {
                size_t contador = 0;
                printf("\n=== LISTA DE ALUNOS (%zu) ===\n", aluno_quantidade(lista));
                aluno_listar(lista, imprimir_aluno, &contador);
            }
        } else if (opcao != 0) {
            printf("  [!] Opcao invalida.\n");
        }
    } while (opcao != 0);
}

/* ============================================================================
 * SUBMENU: GERENCIAMENTO DE CURSOS
 * ============================================================================ */

static void menu_cursos(ListaCurso *lista) {
    int opcao;
    do {
        printf("\n--- GESTAO DE CURSOS (Total cadastrado: %zu) ---\n", curso_quantidade(lista));
        printf("1. Cadastrar novo curso\n");
        printf("2. Buscar curso por ID\n");
        printf("3. Atualizar curso\n");
        printf("4. Remover curso por ID\n");
        printf("5. Listar todos os cursos\n");
        printf("0. Voltar ao menu principal\n");
        opcao = ler_inteiro("Escolha uma opcao: ");

        if (opcao == 1) {
            Curso novo;
            memset(&novo, 0, sizeof(Curso));
            novo.idCurso = ler_inteiro("ID do Curso (inteiro positivo): ");
            ler_string("Nome do curso: ", novo.nome, sizeof(novo.nome));
            ler_string("Descricao: ", novo.descricao, sizeof(novo.descricao));
            novo.cargaHoraria = ler_inteiro("Carga horaria (em horas): ");
            ler_string("Nivel (Iniciante/Intermediario/Avancado): ",
                       novo.nivelDificuldade, sizeof(novo.nivelDificuldade));
            ler_string("Situacao (Ativo/Inativo): ", novo.situacao, sizeof(novo.situacao));

            if (curso_inserir(lista, &novo)) {
                printf("  [OK] Curso '%s' (ID %d) cadastrado!\n", novo.nome, novo.idCurso);
            } else {
                printf("  [ERRO] Nao foi possivel cadastrar (ID invalido/duplicado ou falha de memoria).\n");
            }
        } else if (opcao == 2) {
            if (curso_quantidade(lista) == 0) {
                printf("  [AVISO] Nenhum curso cadastrado.\n");
                continue;
            }
            int id = ler_inteiro("Informe o ID do curso: ");
            const Curso *encontrado = curso_buscar_id(lista, id);
            if (encontrado != NULL) {
                size_t idx = 0;
                printf("  [OK] Curso localizado:\n");
                imprimir_curso(encontrado, &idx);
            } else {
                printf("  [ERRO] Curso com ID %d nao encontrado.\n", id);
            }
        } else if (opcao == 3) {
            if (curso_quantidade(lista) == 0) {
                printf("  [AVISO] Lista de cursos vazia.\n");
                continue;
            }
            int id = ler_inteiro("ID do curso a atualizar: ");
            const Curso *atual = curso_buscar_id(lista, id);
            if (atual == NULL) {
                printf("  [ERRO] Curso com ID %d nao encontrado.\n", id);
                continue;
            }
            Curso editado = *atual;
            printf("Atualizando curso '%s' (ID %d):\n", atual->nome, atual->idCurso);
            ler_string("Novo nome: ", editado.nome, sizeof(editado.nome));
            ler_string("Nova descricao: ", editado.descricao, sizeof(editado.descricao));
            editado.cargaHoraria = ler_inteiro("Nova carga horaria: ");
            ler_string("Novo nivel: ", editado.nivelDificuldade, sizeof(editado.nivelDificuldade));
            ler_string("Nova situacao (Ativo/Inativo): ", editado.situacao, sizeof(editado.situacao));

            if (curso_atualizar(lista, id, &editado)) {
                printf("  [OK] Curso atualizado com sucesso!\n");
            } else {
                printf("  [ERRO] Falha ao atualizar curso.\n");
            }
        } else if (opcao == 4) {
            if (curso_quantidade(lista) == 0) {
                printf("  [AVISO] Lista de cursos vazia. Nada para remover.\n");
                continue;
            }
            int id = ler_inteiro("ID do curso a remover: ");
            if (curso_remover(lista, id)) {
                printf("  [OK] Curso ID %d removido com sucesso!\n", id);
            } else {
                printf("  [ERRO] Curso ID %d nao encontrado.\n", id);
            }
        } else if (opcao == 5) {
            if (curso_quantidade(lista) == 0) {
                printf("  [AVISO] Nenhum curso cadastrado.\n");
            } else {
                size_t contador = 0;
                printf("\n=== CATALOGO DE CURSOS (%zu) ===\n", curso_quantidade(lista));
                curso_listar(lista, imprimir_curso, &contador);
            }
        } else if (opcao != 0) {
            printf("  [!] Opcao invalida.\n");
        }
    } while (opcao != 0);
}

/* ============================================================================
 * SUBMENU: GERENCIAMENTO DE INSTRUMENTOS (ENTIDADE PRINCIPAL DO ACERVO)
 * ============================================================================ */

static void menu_instrumentos(ListaInstrumento *lista) {
    int opcao;
    do {
        printf("\n--- GESTAO DE INSTRUMENTOS / ACERVO (Total: %zu) ---\n",
               instrumento_quantidade(lista));
        printf("1. Cadastrar instrumento no acervo\n");
        printf("2. Buscar instrumento por tombamento/serie\n");
        printf("3. Atualizar estado ou dados do instrumento\n");
        printf("4. Registrar emprestimo ou devolucao (atalho de situacao)\n");
        printf("5. Remover instrumento do acervo\n");
        printf("6. Listar todo o acervo de instrumentos\n");
        printf("0. Voltar ao menu principal\n");
        opcao = ler_inteiro("Escolha uma opcao: ");

        if (opcao == 1) {
            Instrumento novo;
            memset(&novo, 0, sizeof(Instrumento));
            ler_string("Numero de identificacao/tombamento (ex: TOMB-005): ",
                       novo.numIdentificacao, sizeof(novo.numIdentificacao));
            ler_string("Nome do instrumento (ex: Violao, Flauta): ",
                       novo.nome, sizeof(novo.nome));
            ler_string("Marca: ", novo.marca, sizeof(novo.marca));
            ler_string("Modelo: ", novo.modelo, sizeof(novo.modelo));
            ler_string("Estado de conservacao (Novo/Usado/Manutencao): ",
                       novo.estadoConservacao, sizeof(novo.estadoConservacao));
            ler_string("Situacao (Disponivel/Emprestado): ",
                       novo.situacao, sizeof(novo.situacao));

            if (instrumento_inserir(lista, &novo)) {
                printf("  [OK] Instrumento '%s' (%s) adicionado ao acervo!\n",
                       novo.nome, novo.numIdentificacao);
            } else {
                printf("  [ERRO] Falha ao cadastrar (tombamento vazio/duplicado ou falta de memoria).\n");
            }
        } else if (opcao == 2) {
            if (instrumento_quantidade(lista) == 0) {
                printf("  [AVISO] O acervo de instrumentos esta vazio.\n");
                continue;
            }
            char id[INSTRUMENTO_ID_TAM];
            ler_string("Informe o numero de identificacao/tombamento: ", id, sizeof(id));
            const Instrumento *encontrado = instrumento_buscar_id(lista, id);
            if (encontrado != NULL) {
                size_t idx = 0;
                printf("  [OK] Instrumento localizado:\n");
                imprimir_instrumento(encontrado, &idx);
            } else {
                printf("  [ERRO] Instrumento '%s' nao encontrado no acervo.\n", id);
            }
        } else if (opcao == 3) {
            if (instrumento_quantidade(lista) == 0) {
                printf("  [AVISO] Acervo vazio.\n");
                continue;
            }
            char id[INSTRUMENTO_ID_TAM];
            ler_string("Numero de identificacao do instrumento: ", id, sizeof(id));
            const Instrumento *atual = instrumento_buscar_id(lista, id);
            if (atual == NULL) {
                printf("  [ERRO] Instrumento '%s' nao encontrado.\n", id);
                continue;
            }
            Instrumento editado = *atual;
            printf("Atualizando '%s' (%s):\n", atual->nome, atual->numIdentificacao);
            ler_string("Novo nome: ", editado.nome, sizeof(editado.nome));
            ler_string("Nova marca: ", editado.marca, sizeof(editado.marca));
            ler_string("Novo modelo: ", editado.modelo, sizeof(editado.modelo));
            ler_string("Novo estado (Novo/Usado/Manutencao): ",
                       editado.estadoConservacao, sizeof(editado.estadoConservacao));
            ler_string("Nova situacao (Disponivel/Emprestado): ",
                       editado.situacao, sizeof(editado.situacao));

            if (instrumento_atualizar(lista, id, &editado)) {
                printf("  [OK] Instrumento atualizado com sucesso!\n");
            } else {
                printf("  [ERRO] Nao foi possivel atualizar o instrumento.\n");
            }
        } else if (opcao == 4) {
            if (instrumento_quantidade(lista) == 0) {
                printf("  [AVISO] Acervo vazio.\n");
                continue;
            }
            char id[INSTRUMENTO_ID_TAM];
            ler_string("Tombamento do instrumento para emprestimo/devolucao: ", id, sizeof(id));
            const Instrumento *atual = instrumento_buscar_id(lista, id);
            if (atual == NULL) {
                printf("  [ERRO] Instrumento '%s' nao encontrado.\n", id);
                continue;
            }
            Instrumento atualizado = *atual;
            if (strcmp(atual->situacao, "Disponivel") == 0) {
                if (strcmp(atual->estadoConservacao, "Manutencao") == 0) {
                    printf("  [ERRO] Instrumento em Manutencao nao pode ser emprestado.\n");
                    continue;
                }
                strcpy(atualizado.situacao, "Emprestado");
                if (instrumento_atualizar(lista, id, &atualizado)) {
                    printf("  [OK] Emprestimo registrado! '%s' (%s) agora esta Emprestado.\n",
                           atualizado.nome, atualizado.numIdentificacao);
                }
            } else {
                strcpy(atualizado.situacao, "Disponivel");
                if (instrumento_atualizar(lista, id, &atualizado)) {
                    printf("  [OK] Devolucao registrada! '%s' (%s) voltou a ficar Disponivel.\n",
                           atualizado.nome, atualizado.numIdentificacao);
                }
            }
        } else if (opcao == 5) {
            if (instrumento_quantidade(lista) == 0) {
                printf("  [AVISO] Acervo vazio. Nada para remover.\n");
                continue;
            }
            char id[INSTRUMENTO_ID_TAM];
            ler_string("Tombamento do instrumento a remover: ", id, sizeof(id));
            if (instrumento_remover(lista, id)) {
                printf("  [OK] Instrumento '%s' removido do acervo.\n", id);
            } else {
                printf("  [ERRO] Instrumento '%s' nao encontrado.\n", id);
            }
        } else if (opcao == 6) {
            if (instrumento_quantidade(lista) == 0) {
                printf("  [AVISO] Nenhum instrumento cadastrado no acervo.\n");
            } else {
                size_t contador = 0;
                printf("\n=== INVENTARIO DE INSTRUMENTOS (%zu) ===\n",
                       instrumento_quantidade(lista));
                instrumento_listar(lista, imprimir_instrumento, &contador);
            }
        } else if (opcao != 0) {
            printf("  [!] Opcao invalida.\n");
        }
    } while (opcao != 0);
}

/* ============================================================================
 * PROGRAMA PRINCIPAL
 * ============================================================================ */

int main(void) {
    ListaAluno *alunos = aluno_criar();
    ListaCurso *cursos = curso_criar();
    ListaInstrumento *instrumentos = instrumento_criar();

    /* Verificação obrigatória de falha de alocação inicial */
    if (alunos == NULL || cursos == NULL || instrumentos == NULL) {
        fprintf(stderr, "[ERRO CRITICO] Falha ao alocar memoria para as estruturas do sistema.\n");
        aluno_destruir(alunos);
        curso_destruir(cursos);
        instrumento_destruir(instrumentos);
        return EXIT_FAILURE;
    }

    /* Carrega registros iniciais para simular um ambiente real da escola de música */
    carregar_dados_iniciais(alunos, cursos, instrumentos);

    int opcao;
    do {
        printf("\n====================================================\n");
        printf("   SISTEMA DE GESTAO - ESCOLA DE MUSICA (TADs)      \n");
        printf("====================================================\n");
        printf("Resumo: %zu Alunos | %zu Cursos | %zu Instrumentos\n",
               aluno_quantidade(alunos),
               curso_quantidade(cursos),
               instrumento_quantidade(instrumentos));
        printf("----------------------------------------------------\n");
        printf("1. Gerenciar Alunos\n");
        printf("2. Gerenciar Cursos\n");
        printf("3. Gerenciar Instrumentos (Acervo)\n");
        printf("0. Encerrar sistema e liberar memoria\n");
        opcao = ler_inteiro("Selecione uma area: ");

        switch (opcao) {
            case 1:
                menu_alunos(alunos);
                break;
            case 2:
                menu_cursos(cursos);
                break;
            case 3:
                menu_instrumentos(instrumentos);
                break;
            case 0:
                printf("\nEncerrando sistema e liberando toda a memoria dinamica...\n");
                break;
            default:
                printf("  [!] Opcao invalida. Tente novamente.\n");
                break;
        }
    } while (opcao != 0);

    /* Liberação integral da memória dinâmica antes de sair */
    aluno_destruir(alunos);
    curso_destruir(cursos);
    instrumento_destruir(instrumentos);

    printf("Memoria liberada com sucesso. Ate logo!\n");
    return EXIT_SUCCESS;
}
