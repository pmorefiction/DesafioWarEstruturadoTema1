#include <stdio.h>
#include <string.h>

/*
    Estrutura: Territorio
    ---------------------
    Representa um território com:
      - nome: nome do território
      - cor: cor do exército
      - tropas: número de tropas no território
*/
struct Territorio {
    char nome[30];
    char cor[10];
    int tropas;
};

int main() {
    // Declara um vetor de 5 territórios
    struct Territorio territorios[5];

    printf("=== SISTEMA DE CADASTRO DE TERRITORIOS ===\n\n");

    // Entrada de dados para os 5 territórios
    for (int i = 0; i < 5; i++) {
        printf("Cadastro do %d territorio:\n", i + 1);

        // Leitura do nome do território
        printf("Digite o nome do territorio: ");
        scanf(" %29[^\n]", territorios[i].nome);  // lê até 29 caracteres, evitando overflow

        // Leitura da cor do exército
        printf("Digite a cor do exercito: ");
        scanf(" %9s", territorios[i].cor); // lê até 9 caracteres

        // Leitura da quantidade de tropas
        printf("Digite a quantidade de tropas: ");
        scanf("%d", &territorios[i].tropas);

        printf("\n");
    }

    // Exibição dos dados cadastrados
    printf("\n=== DADOS DOS TERRITORIOS CADASTRADOS ===\n\n");
    for (int i = 0; i < 5; i++) {
        printf("Territorio %d:\n", i + 1);
        printf("Nome: %s\n", territorios[i].nome);
        printf("Cor do exercito: %s\n", territorios[i].cor);
        printf("Quantidade de tropas: %d\n", territorios[i].tropas);
        printf("---------------------------------------\n");
    }

    printf("Fim do programa.\n");
    return 0;
}
