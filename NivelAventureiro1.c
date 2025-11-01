#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Estrutura principal dos territórios
typedef struct {
    char nome[30];
    char cor[10];
    int tropas;
} Territorio;

// ----------- PROTÓTIPOS -------------
void cadastrarTerritorios(Territorio *mapa, int n);
void exibirTerritorios(Territorio *mapa, int n);
void atacar(Territorio *atacante, Territorio *defensor);
void liberarMemoria(Territorio *mapa);

// ------------------------------------
int main() {
    srand(time(NULL)); // Garante aleatoriedade nas batalhas

    int n;
    printf("Quantos territorios deseja cadastrar? ");
    scanf("%d", &n);
    getchar(); // Limpa o buffer

    // Alocação dinâmica do vetor de territórios
    Territorio *mapa = (Territorio*) calloc(n, sizeof(Territorio));
    if (mapa == NULL) {
        printf("Erro ao alocar memoria!\n");
        return 1;
    }

    cadastrarTerritorios(mapa, n);
    exibirTerritorios(mapa, n);

    int iAtacante, iDefensor;
    printf("\nEscolha o indice do territorio atacante: ");
    scanf("%d", &iAtacante);
    printf("Escolha o indice do territorio defensor: ");
    scanf("%d", &iDefensor);

    // Valida se o ataque é permitido
    if (iAtacante < 0 || iAtacante >= n || iDefensor < 0 || iDefensor >= n) {
        printf("Indices invalidos!\n");
    } else if (strcmp(mapa[iAtacante].cor, mapa[iDefensor].cor) == 0) {
        printf("Nao e permitido atacar um territorio da mesma cor!\n");
    } else {
        atacar(&mapa[iAtacante], &mapa[iDefensor]);
        printf("\n--- Situacao apos o ataque ---\n");
        exibirTerritorios(mapa, n);
    }

    liberarMemoria(mapa);
    return 0;
}

// ----------- FUNÇÕES -------------

// Cadastra os territórios
void cadastrarTerritorios(Territorio *mapa, int n) {
    for (int i = 0; i < n; i++) {
        printf("\nCadastro do territorio %d\n", i);
        printf("Nome: ");
        fgets(mapa[i].nome, 30, stdin);
        mapa[i].nome[strcspn(mapa[i].nome, "\n")] = '\0'; // Remove o \n

        printf("Cor (dono): ");
        fgets(mapa[i].cor, 10, stdin);
        mapa[i].cor[strcspn(mapa[i].cor, "\n")] = '\0';

        printf("Quantidade de tropas: ");
        scanf("%d", &mapa[i].tropas);
        getchar();
    }
}

// Exibe todos os territórios e seus dados
void exibirTerritorios(Territorio *mapa, int n) {
    printf("\n--- Territorios cadastrados ---\n");
    for (int i = 0; i < n; i++) {
        printf("[%d] Nome: %s | Cor: %s | Tropas: %d\n",
               i, mapa[i].nome, mapa[i].cor, mapa[i].tropas);
    }
}

// Simula um ataque entre dois territórios
void atacar(Territorio *atacante, Territorio *defensor) {
    printf("\n%s (cor %s) ataca %s (cor %s)!\n",
           atacante->nome, atacante->cor, defensor->nome, defensor->cor);

    int dadoAtacante = rand() % 6 + 1;
    int dadoDefensor = rand() % 6 + 1;

    printf("Dado atacante: %d | Dado defensor: %d\n",
           dadoAtacante, dadoDefensor);

    if (dadoAtacante > dadoDefensor) {
        printf("%s conquistou o territorio %s!\n", atacante->cor, defensor->nome);
        strcpy(defensor->cor, atacante->cor);
        defensor->tropas = atacante->tropas / 2;
        atacante->tropas -= defensor->tropas;
    } else {
        printf("%s defendeu com sucesso!\n", defensor->cor);
        atacante->tropas--;
        if (atacante->tropas < 0) atacante->tropas = 0;
    }
}

// Libera a memória
void liberarMemoria(Territorio *mapa) {
    free(mapa);
    printf("\nMemoria liberada com sucesso!\n");
}
