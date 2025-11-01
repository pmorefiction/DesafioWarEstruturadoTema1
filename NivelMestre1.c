#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// --------------------- ESTRUTURA ---------------------
typedef struct {
    char nome[30];
    char cor[10];
    int tropas;
} Territorio;

// --------------------- PROTÓTIPOS ---------------------
void cadastrarTerritorios(Territorio *mapa, int n);
void exibirTerritorios(Territorio *mapa, int n);
void atacar(Territorio *atacante, Territorio *defensor);
void atribuirMissao(char *destino, char *missoes[], int totalMissoes);
int verificarMissao(char *missao, Territorio *mapa, int n, char *corJogador);
void liberarMemoria(Territorio *mapa, char **missoesJogadores, int numJogadores);

// --------------------- MAIN ---------------------
int main() {
    srand(time(NULL));

    int n, numJogadores = 2;
    printf("Quantos territorios deseja cadastrar? ");
    scanf("%d", &n);
    getchar();

    Territorio *mapa = (Territorio*) calloc(n, sizeof(Territorio));
    if (mapa == NULL) {
        printf("Erro ao alocar memoria!\n");
        return 1;
    }

    cadastrarTerritorios(mapa, n);
    exibirTerritorios(mapa, n);

    // Cria vetor de missões disponíveis
    char *missoesDisponiveis[] = {
        "Conquistar 2 territorios seguidos",
        "Eliminar todas as tropas da cor vermelha",
        "Controlar pelo menos 3 territorios",
        "Conquistar 1 territorio azul",
        "Manter todos os seus territorios com mais de 5 tropas"
    };
    int totalMissoes = 5;

    // Aloca dinamicamente as missões dos jogadores
    char **missoesJogadores = (char**) malloc(numJogadores * sizeof(char*));
    for (int i = 0; i < numJogadores; i++) {
        missoesJogadores[i] = (char*) malloc(100 * sizeof(char));
        atribuirMissao(missoesJogadores[i], missoesDisponiveis, totalMissoes);
        printf("\nJogador %d recebeu a missao: %s\n", i + 1, missoesJogadores[i]);
    }

    // Loop de jogadas (simplificado)
    int iAtacante, iDefensor;
    char corJogador[10];
    while (1) {
        printf("\n--- NOVO TURNO ---\n");
        exibirTerritorios(mapa, n);

        printf("\nCor do jogador da vez: ");
        fgets(corJogador, 10, stdin);
        corJogador[strcspn(corJogador, "\n")] = '\0';

        printf("Escolha o indice do territorio atacante: ");
        scanf("%d", &iAtacante);
        printf("Escolha o indice do territorio defensor: ");
        scanf("%d", &iDefensor);
        getchar();

        if (iAtacante < 0 || iAtacante >= n || iDefensor < 0 || iDefensor >= n) {
            printf("Indices invalidos!\n");
            continue;
        }
        if (strcmp(mapa[iAtacante].cor, mapa[iDefensor].cor) == 0) {
            printf("Nao pode atacar territorio da mesma cor!\n");
            continue;
        }

        atacar(&mapa[iAtacante], &mapa[iDefensor]);

        // Verifica se algum jogador cumpriu sua missão
        for (int i = 0; i < numJogadores; i++) {
            if (verificarMissao(missoesJogadores[i], mapa, n, mapa[i].cor)) {
                printf("\n🎉 Jogador %d venceu! Cumpriu a missao: %s\n",
                       i + 1, missoesJogadores[i]);
                liberarMemoria(mapa, missoesJogadores, numJogadores);
                return 0;
            }
        }
    }

    liberarMemoria(mapa, missoesJogadores, numJogadores);
    return 0;
}

// --------------------- FUNÇÕES ---------------------

void cadastrarTerritorios(Territorio *mapa, int n) {
    for (int i = 0; i < n; i++) {
        printf("\nCadastro do territorio %d\n", i);
        printf("Nome: ");
        fgets(mapa[i].nome, 30, stdin);
        mapa[i].nome[strcspn(mapa[i].nome, "\n")] = '\0';

        printf("Cor (dono): ");
        fgets(mapa[i].cor, 10, stdin);
        mapa[i].cor[strcspn(mapa[i].cor, "\n")] = '\0';

        printf("Tropas: ");
        scanf("%d", &mapa[i].tropas);
        getchar();
    }
}

void exibirTerritorios(Territorio *mapa, int n) {
    printf("\n--- ESTADO ATUAL DO MAPA ---\n");
    for (int i = 0; i < n; i++) {
        printf("[%d] %s | Cor: %s | Tropas: %d\n",
               i, mapa[i].nome, mapa[i].cor, mapa[i].tropas);
    }
}

void atacar(Territorio *atacante, Territorio *defensor) {
    printf("\n%s (cor %s) ataca %s (cor %s)\n",
           atacante->nome, atacante->cor, defensor->nome, defensor->cor);

    int dadoAtacante = rand() % 6 + 1;
    int dadoDefensor = rand() % 6 + 1;

    printf("Dado atacante: %d | Dado defensor: %d\n", dadoAtacante, dadoDefensor);

    if (dadoAtacante > dadoDefensor) {
        printf("O atacante venceu e conquistou o territorio!\n");
        strcpy(defensor->cor, atacante->cor);
        defensor->tropas = atacante->tropas / 2;
        atacante->tropas -= defensor->tropas;
    } else {
        printf("O defensor resistiu!\n");
        atacante->tropas--;
        if (atacante->tropas < 0) atacante->tropas = 0;
    }
}

// Sorteia uma missão e copia para o jogador
void atribuirMissao(char *destino, char *missoes[], int totalMissoes) {
    int sorteio = rand() % totalMissoes;
    strcpy(destino, missoes[sorteio]);
}

// Verifica se uma missão foi cumprida (regras simples para exemplo)
int verificarMissao(char *missao, Territorio *mapa, int n, char *corJogador) {
    int territoriosControlados = 0;

    for (int i = 0; i < n; i++) {
        if (strcmp(mapa[i].cor, corJogador) == 0)
            territoriosControlados++;
    }

    if (strstr(missao, "3 territorios") && territoriosControlados >= 3)
        return 1;
    if (strstr(missao, "2 territorios") && territoriosControlados >= 2)
        return 1;
    if (strstr(missao, "Eliminar") && territoriosControlados == n)
        return 1;

    return 0;
}

// Libera toda a memória alocada dinamicamente
void liberarMemoria(Territorio *mapa, char **missoesJogadores, int numJogadores) {
    free(mapa);
    for (int i = 0; i < numJogadores; i++)
        free(missoesJogadores[i]);
    free(missoesJogadores);
    printf("\nMemoria liberada com sucesso!\n");
}
