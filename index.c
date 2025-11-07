#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

struct Caso {
    char nome[40];
    char status[15];
    char investigador[15];
    int dificuldade;
};

void limparBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void listarCasos(struct Caso* casos, int total) {
    printf("\n📁 Lista de Casos:\n\n");

    if (total == 0) {
        printf("Nenhum caso cadastrado.\n");
    } else {
        for (int i = 0; i < total; i++) {
            printf("Caso %d:\n", i + 1);
            printf("Nome: %s\n", casos[i].nome);
            printf("Status: %s\n", casos[i].status);
            printf("Investigador: %s\n", casos[i].investigador);
            printf("Dificuldade: %d\n\n", casos[i].dificuldade);
        }
    }
    printf("Pressione enter para continuar: ");
    getchar();
}

void investigar(struct Caso* caso, const char* corInvestigador) {
    int dadoInvestigador = rand() % 6 + 1;
    int dadoCaso = rand() % 6 + 1 + caso->dificuldade / 3;

    printf("\n🔎 O detetive %s investiga o caso '%s' (dificuldade %d)\n",
           corInvestigador, caso->nome, caso->dificuldade);

    printf("Dado Detetive: %d | Dado Caso: %d\n", dadoInvestigador, dadoCaso);

    if (dadoInvestigador > dadoCaso) {
        printf("✅ Caso resolvido com sucesso!\n");
        strcpy(caso->status, "resolvido");
        strcpy(caso->investigador, corInvestigador);
    } else {
        printf("❌ A investigação falhou! O caso permanece aberto.\n");
    }
    printf("\nPressione enter para continuar: ");
    getchar();
}

void atribuirMissao(char* destino, char* missoes[], int totalMissoes) {
    int sorteio = rand() % totalMissoes;
    strcpy(destino, missoes[sorteio]);
}

void exibirMissao(const char* missao, int jogador) {
    printf("\n🕵️ Jogador %d, sua missão é: %s\n", jogador, missao);
}

int verificarMissao(char* missao, struct Caso* casos, int tamanho, const char* corInvestigador) {
    if (strcmp(missao, "Resolver 2 casos") == 0) {
        int resolvidos = 0;
        for (int i = 0; i < tamanho; i++) {
            if (strcmp(casos[i].status, "resolvido") == 0 &&
                strcmp(casos[i].investigador, corInvestigador) == 0) {
                resolvidos++;
            }
        }
        return resolvidos >= 2;
    }

    if (strcmp(missao, "Ser o primeiro a resolver um caso difícil") == 0) {
        for (int i = 0; i < tamanho; i++) {
            if (strcmp(casos[i].status, "resolvido") == 0 &&
                strcmp(casos[i].investigador, corInvestigador) == 0 &&
                casos[i].dificuldade >= 8) {
                return 1;
            }
        }
        return 0;
    }

    if (strcmp(missao, "Resolver todos os casos abertos") == 0) {
        for (int i = 0; i < tamanho; i++) {
            if (strcmp(casos[i].status, "aberto") == 0)
                return 0;
        }
        return 1;
    }

    if (strcmp(missao, "Ter mais casos resolvidos que o rival") == 0) {
        int resolvidos = 0;
        for (int i = 0; i < tamanho; i++) {
            if (strcmp(casos[i].status, "resolvido") == 0 &&
                strcmp(casos[i].investigador, corInvestigador) == 0) {
                resolvidos++;
            }
        }
        return resolvidos >= 2;
    }

    return 0;
}

void liberarMemoria(struct Caso* casos, char** missoesJogadores, int numJogadores) {
    free(casos);
    for (int i = 0; i < numJogadores; i++) {
        free(missoesJogadores[i]);
    }
    free(missoesJogadores);
}

int main() {
    srand(time(NULL));
    int total;
    int opcao;

    printf("Quantos casos deseja cadastrar? ");
    scanf("%d", &total);
    limparBuffer();

    struct Caso* casos = (struct Caso*) calloc(total, sizeof(struct Caso));
    if (casos == NULL) {
        printf("Erro ao alocar memória!\n");
        return 1;
    }

    char* missoesDisponiveis[] = {
        "Resolver 2 casos",
        "Ser o primeiro a resolver um caso difícil",
        "Resolver todos os casos abertos",
        "Ter mais casos resolvidos que o rival"
    };
    int totalMissoes = 4;

    int numJogadores = 2;
    char** missoesJogadores = (char**) malloc(numJogadores * sizeof(char*));
    char investigadores[2][15] = {"azul", "vermelho"};

    for (int i = 0; i < numJogadores; i++) {
        missoesJogadores[i] = (char*) malloc(100 * sizeof(char));
        atribuirMissao(missoesJogadores[i], missoesDisponiveis, totalMissoes);
        exibirMissao(missoesJogadores[i], i + 1);
    }

    int cadastrados = 0;
    int vencedor = -1;

    do {
        printf("\n===== 🕵️ DESAFIO DETECTIVE QUEST =====\n");
        printf("1 - Cadastrar Caso\n");
        printf("2 - Listar Casos\n");
        printf("3 - Investigar Caso\n");
        printf("0 - Sair\n");
        printf("Opção: ");
        scanf("%d", &opcao);
        limparBuffer();

        switch (opcao) {
            case 1:
                if (cadastrados < total) {
                    printf("\nCadastrar Caso:\n");

                    printf("Nome do caso: ");
                    fgets(casos[cadastrados].nome, 40, stdin);
                    casos[cadastrados].nome[strcspn(casos[cadastrados].nome, "\n")] = '\0';

                    strcpy(casos[cadastrados].status, "aberto");
                    strcpy(casos[cadastrados].investigador, "nenhum");

                    printf("Dificuldade (1-10): ");
                    scanf("%d", &casos[cadastrados].dificuldade);
                    limparBuffer();

                    cadastrados++;
                    printf("\nCaso cadastrado com sucesso!\n");
                } else {
                    printf("\nLimite de casos atingido!\n");
                }
                printf("Pressione enter para continuar: ");
                getchar();
                break;

            case 2:
                listarCasos(casos, cadastrados);
                break;

            case 3:
                if (cadastrados == 0) {
                    printf("\nNenhum caso cadastrado!\n");
                } else {
                    listarCasos(casos, cadastrados);
                    int indice, jogador;

                    printf("Qual jogador vai investigar? (1 ou 2): ");
                    scanf("%d", &jogador);
                    printf("Escolha o número do caso: ");
                    scanf("%d", &indice);
                    limparBuffer();

                    if (jogador >= 1 && jogador <= 2 &&
                        indice >= 1 && indice <= cadastrados) {
                        investigar(&casos[indice - 1], investigadores[jogador - 1]);
                    } else {
                        printf("\nOpção inválida!\n");
                        printf("Pressione enter para continuar: ");
                        getchar();
                    }
                }

                for (int j = 0; j < numJogadores; j++) {
                    if (verificarMissao(missoesJogadores[j], casos, cadastrados, investigadores[j])) {
                        vencedor = j;
                    }
                }
                break;

            case 0:
                printf("\nEncerrando o jogo...\n");
                break;

            default:
                printf("\nOpção inválida!\n");
        }

        if (vencedor != -1) {
            printf("\n🏆 Detetive %s venceu cumprindo sua missão: %s\n",
                   investigadores[vencedor], missoesJogadores[vencedor]);
            break;
        }

    } while (opcao != 0);

    liberarMemoria(casos, missoesJogadores, numJogadores);
    return 0;
}
