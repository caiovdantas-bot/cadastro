#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <string.h>

#define MAX_ALUNOS 100

struct Aluno {
    int codigo;
    char nome[50];
    int idade;
    float nota;
};

struct Aluno alunos[MAX_ALUNOS];
int quantidade = 0;

void limparBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

void cadastrar(void) {
    if (quantidade >= MAX_ALUNOS) {
        printf("\nLimite de cadastros atingido!\n");
        return;
    }

    int novoCodigo;
    printf("\n--- CADASTRAR ALUNO ---\n");
    printf("Codigo: ");
    if (scanf("%d", &novoCodigo) != 1) {
        printf("Entrada invalida!\n");
        limparBuffer();
        return;
    }
    limparBuffer();

    for (int i = 0; i < quantidade; i++) {
        if (alunos[i].codigo == novoCodigo) {
            printf("Esse codigo ja existe!\n");
            return;
        }
    }

    alunos[quantidade].codigo = novoCodigo;

    printf("Nome: ");
    if (fgets(alunos[quantidade].nome, sizeof(alunos[quantidade].nome), stdin) != NULL) {
        alunos[quantidade].nome[strcspn(alunos[quantidade].nome, "\n")] = '\0';
    }

    printf("Idade: ");
    if (scanf("%d", &alunos[quantidade].idade) != 1) {
        printf("Idade invalida!\n");
        limparBuffer();
        return;
    }

    printf("Nota: ");
    if (scanf("%f", &alunos[quantidade].nota) != 1) {
        printf("Nota invalida!\n");
        limparBuffer();
        return;
    }
    limparBuffer();

    quantidade++;
    printf("\nAluno cadastrado com sucesso!\n");
}

void listar(void) {
    printf("\n--- LISTA DE ALUNOS ---\n");

    if (quantidade == 0) {
        printf("Nenhum aluno cadastrado!\n");
        return;
    }

    for (int i = 0; i < quantidade; i++) {
        printf("\nCodigo: %d\n", alunos[i].codigo);
        printf("Nome: %s\n", alunos[i].nome);
        printf("Idade: %d\n", alunos[i].idade);
        printf("Nota: %.2f\n", alunos[i].nota);
        printf("--------------------------------\n");
    }
}

void atualizar(void) {
    int codigo;
    int encontrado = 0;

    printf("\n--- ATUALIZAR ALUNO ---\n");
    printf("Digite o codigo do aluno: ");
    if (scanf("%d", &codigo) != 1) {
        printf("Codigo invalido!\n");
        limparBuffer();
        return;
    }
    limparBuffer();

    for (int i = 0; i < quantidade; i++) {
        if (alunos[i].codigo == codigo) {
            encontrado = 1;
            printf("\nAluno encontrado!\n");

            printf("Novo nome: ");
            if (fgets(alunos[i].nome, sizeof(alunos[i].nome), stdin) != NULL) {
                alunos[i].nome[strcspn(alunos[i].nome, "\n")] = '\0';
            }

            printf("Nova idade: ");
            scanf("%d", &alunos[i].idade);

            printf("Nova nota: ");
            scanf("%f", &alunos[i].nota);
            limparBuffer();

            printf("\nCadastro atualizado com sucesso!\n");
            break;
        }
    }

    if (!encontrado) {
        printf("\nAluno nao encontrado!\n");
    }
}

void excluir(void) {
    int codigo;
    int encontrado = 0;

    printf("\n--- EXCLUIR ALUNO ---\n");
    printf("Digite o codigo do aluno: ");
    if (scanf("%d", &codigo) != 1) {
        printf("Codigo invalido!\n");
        limparBuffer();
        return;
    }
    limparBuffer();

    for (int i = 0; i < quantidade; i++) {
        if (alunos[i].codigo == codigo) {
            encontrado = 1;

            for (int j = i; j < quantidade - 1; j++) {
                alunos[j] = alunos[j + 1];
            }

            quantidade--;
            printf("\nAluno excluido com sucesso!\n");
            break;
        }
    }

    if (!encontrado) {
        printf("\nAluno nao encontrado!\n");
    }
}

int main(void) {
    setlocale(LC_ALL, "Portuguese");
    int opc;

    do {
        printf("\n----------------\n");
        printf("SISTEMA DE ALUNOS\n");
        printf("----------------\n");
        printf("1 - Cadastrar aluno\n");
        printf("2 - Listar alunos\n");
        printf("3 - Atualizar aluno\n");
        printf("4 - Excluir aluno\n");
        printf("0 - Sair\n");
        printf("----------------\n");
        printf("Escolha uma opcao: ");

        if (scanf("%d", &opc) != 1) {
            printf("\nOpcao invalida!\n");
            limparBuffer();
            opc = -1;
            continue;
        }
        limparBuffer();

        switch (opc) {
            case 1:
                cadastrar();
                break;
            case 2:
                listar();
                break;
            case 3:
                atualizar();
                break;
            case 4:
                excluir();
                break;
            case 0:
                printf("\nEncerrando o sistema...\n");
                break;
            default:
                printf("\nOpcao invalida!\n");
                break;
        }
    } while (opc != 0);

    return 0;
}
