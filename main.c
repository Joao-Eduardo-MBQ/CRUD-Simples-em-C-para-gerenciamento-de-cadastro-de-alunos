#include <stdio.h>
#include <string.h>
#include <ctype.h> 
#include <stdlib.h> 
#include <stdbool.h>
#include "FuncsVer.c" 
#include "FuncsVer.h" 
#include <windows.h> // Para criar o CRUD

//Struct
typedef struct aluno {
    char nome[50];
    int idade;
    float nota;
} Aluno;

// Variavel global da struct
Aluno a;

// Prototipos das funções CRUD
void cadastrarAluno();
void verAlunos();
void atualizarAluno();
void removerAluno();

// função para buscar aluno já cadastrado

int buscarAluno(const char *Nomebuscar) {

    FILE *alunos = fopen("alunos.dat", "rb");
    if (alunos == NULL) {
        printf("Erro ao abrir o arquivo.\n");
        return 0;
    }

    Aluno a;   // <-- variável necessária
    int encontrou = 0;
    
    while (fread(&a, sizeof(Aluno), 1, alunos)) {
        if (strcmp(a.nome, Nomebuscar) == 0) {
            encontrou = 1;
            break;
        }
    }

    fclose(alunos);
    return encontrou;
}


// função para adicionar aluno ao arquivo
void cadastrarAluno() {
    FILE*alunos = fopen("alunos.dat", "ab");
    
    // Entrada do nome com validação
    while(true) {
        printf("Digite o nome do aluno: ");
        fgets(a.nome, sizeof(a.nome), stdin);
        a.nome[strcspn(a.nome, "\n")] = 0; // remove o '\n'

        if(verificar_char(a.nome)) {
            break;
        } else {
            printf("Nome inválido. Por favor, insira apenas letras.\n");
        }
    }

    // Entrada da idade com validação
    char idade_str[10];
    while(true) {
        printf("Digite a idade do aluno: ");
        fgets(idade_str, sizeof(idade_str), stdin);
        idade_str[strcspn(idade_str, "\n")] = 0; // remove '\n'

        if(verificar_int(idade_str)) {
            a.idade = atoi(idade_str); // converte string para int
            break;
        } else {
            printf("Idade inválida. Por favor, insira um número inteiro positivo.\n");
        }
    }

    // Entrada da nota com validação
    char nota_str[10];
    while(true) {
        printf("Digite a nota do aluno: ");
        fgets(nota_str, sizeof(nota_str), stdin);
        nota_str[strcspn(nota_str, "\n")] = 0; // remove '\n'

            if(verificar_float(nota_str)) {
                a.nota = atof(nota_str); // converte string para float
                break;
            } else {
                printf("Nota inválida. Por favor, insira um número válido.\n");
            }
    }

    // Escreve os dados no arquivo
    fwrite(&a, sizeof(Aluno), 1, alunos);
    fclose(alunos);
    printf("Aluno cadastrado com sucesso!\n");
}

// função para ver alunos cadastrados
void verAlunos() {
    FILE*alunos = fopen("alunos.dat", "rb");
    printf("\nLista de Alunos Cadastrados:\n");
    printf("----------------------------\n");
    
    // Lê e exibe os dados dos alunos
    while(fread(&a, sizeof(Aluno), 1, alunos)) {
        printf("Nome: %s\n", a.nome);
        printf("Idade: %d\n", a.idade);
        printf("Nota: %.2f\n", a.nota);
        printf("----------------------------\n");
    }
    fclose(alunos);
}

// função para remover aluno cadastrado
void removerAluno() {
    char nomeRemover[50];
    printf("Digite o nome do aluno a ser removido: ");
    fgets(nomeRemover, sizeof(nomeRemover), stdin);
    nomeRemover[strcspn(nomeRemover, "\n")] = 0; // remove '\n'

    FILE*alunos = fopen("alunos.dat", "rb");
    FILE*temp = fopen("temp.dat", "wb");
    bool encontrado = false;

    // Copia todos os alunos, exceto o que será removido, para um arquivo temporário
    while(fread(&a, sizeof(Aluno), 1, alunos)) {
        if(strcmp(a.nome, nomeRemover) != 0) {
            fwrite(&a, sizeof(Aluno), 1, temp);
        } else {
            encontrado = true;
        }
    }

    fclose(alunos);
    fclose(temp);

    // Substitui o arquivo original pelo temporário
    remove("alunos.dat");
    rename("temp.dat", "alunos.dat");

    if(encontrado) {
        printf("Aluno removido com sucesso!\n");
    } else {
        printf("Aluno não encontrado.\n");
    }
}

// função para atualizar dados do aluno cadastrado
void atualizarAluno() {
    char nomeAtualizar[50];
    printf("Digite o nome do aluno a ser atualizado: ");
    fgets(nomeAtualizar, sizeof(nomeAtualizar), stdin);
    nomeAtualizar[strcspn(nomeAtualizar, "\n")] = 0; // remove '\n'

    FILE*alunos = fopen("alunos.dat", "rb+");
    bool encontrado = false;

    // Procura pelo aluno e atualiza os dados
    while(fread(&a, sizeof(Aluno), 1, alunos)) {
        if(strcmp(a.nome, nomeAtualizar) == 0) {
            encontrado = true;

            // Entrada do novo nome com validação
            while(true) {
                printf("Digite o novo nome do aluno: ");
                fgets(a.nome, sizeof(a.nome), stdin);
                a.nome[strcspn(a.nome, "\n")] = 0; // remove o '\n'

                if(verificar_char(a.nome)) {
                    break;
                } else {
                    printf("Nome inválido. Por favor, insira apenas letras.\n");
                }
            }

            // Entrada da nova idade com validação
            char idade_str[10];
            while(true) {
                printf("Digite a nova idade do aluno: ");
                fgets(idade_str, sizeof(idade_str), stdin);
                idade_str[strcspn(idade_str, "\n")] = 0; // remove '\n'

                if(verificar_int(idade_str)) {
                    a.idade = atoi(idade_str); // converte string para int
                    break;
                } else {
                    printf("Idade inválida. Por favor, insira um número inteiro positivo.\n");
                }
            }

            // Entrada da nova nota com validação
            char nota_str[10];
            while(true) {
                printf("Digite a nova nota do aluno: ");
                fgets(nota_str, sizeof(nota_str), stdin);
                nota_str[strcspn(nota_str, "\n")] = 0; // remove '\n'

                if(verificar_float(nota_str)) {
                    a.nota = atof(nota_str); // converte string para float
                    break;
                } else {
                    printf("Nota inválida. Por favor, insira um número válido.\n");
                }
            }

            // Move o ponteiro do arquivo para o início do registro atual
            fseek(alunos, -(long)sizeof(Aluno), SEEK_CUR);
            fwrite(&a, sizeof(Aluno), 1, alunos);
            printf("Dados do aluno atualizados com sucesso!\n");
            break;
        }
    }
    fclose(alunos);
    if(!encontrado) {
        printf("Aluno não encontrado.\n");
    }
}

// função principal
int main() {
    char resp;

    while(true) {
        printf("\nMenu:\n");
        printf("1. Cadastrar Aluno\n");
        printf("2. Ver Alunos Cadastrados\n");
        printf("3. Atualizar Aluno Cadastrado\n");
        printf("4. Remover Aluno Cadastrado\n");
        printf("5. Sair\n");
        printf("Escolha uma opção: ");
        resp = getchar();
        getchar(); // limpa o buffer

        if(resp == '1') {
            cadastrarAluno();
        } else if (resp == '2') {
            verAlunos();
        } else if (resp == '3') {
            atualizarAluno();
        } else if (resp == '4') {
            removerAluno();
        } else if (resp == '5') {
            printf("Saindo do programa.\n");
            break;
        } else {
            printf("Opção inválida. Tente novamente.\n");
        }
    }
    return 0;
}
