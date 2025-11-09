#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_TERRITORIOS 10
#define MAX_JOGADORES 2
#define TAM_STRING 100
#define TOTAL_MISSOES 5

// Estrutura de Território
typedef struct {
    char nome[30];
    char cor[10];
    int tropas;
} Territorio;

// Protótipos de função
void limparBufferEntrada();
void atribuirMissao(char* destino, const char* missoes[], int totalMissoes);
void exibirMissao(const char* missao);
int verificarMissao(const char* missao, Territorio* mapa, int tamanho);
void atacar(Territorio* atacante, Territorio* defensor);
void exibirMapa(const Territorio* mapa, int tamanho);
void liberarMemoria(Territorio* mapa, char** missoesJogadores);

// Função principal
int main(void) {
    srand((unsigned int)time(NULL));

    // Aloca o mapa dinamicamente
    Territorio* mapa = (Territorio*)calloc(MAX_TERRITORIOS, sizeof(Territorio));
    if (mapa == NULL) {
        printf("Erro ao alocar memoria para o mapa.\n");
        return 1;
    }

    // Inicializa os territórios
    for (int i = 0; i < MAX_TERRITORIOS; i++) {
        sprintf_s(mapa[i].nome, sizeof(mapa[i].nome), "Territorio %d", i + 1);
        strcpy_s(mapa[i].cor, sizeof(mapa[i].cor), (i % 2 == 0) ? "Vermelho" : "Azul");
        mapa[i].tropas = rand() % 10 + 1;
    }

    // Missões pré-definidas
    const char* missoes[TOTAL_MISSOES] = {
        "Conquistar 3 territorios seguidos",
        "Eliminar todas as tropas da cor Vermelho",
        "Conquistar 2 territorios da cor Azul",
        "Ter mais de 20 tropas no total",
        "Manter 3 territorios com mais de 5 tropas"
    };

    // Aloca as missões dos jogadores dinamicamente
    char** missoesJogadores = (char**)malloc(MAX_JOGADORES * sizeof(char*));
    for (int i = 0; i < MAX_JOGADORES; i++) {
        missoesJogadores[i] = (char*)malloc(TAM_STRING * sizeof(char));
    }

    // Atribui e exibe a missão de cada jogador
    for (int i = 0; i < MAX_JOGADORES; i++) {
        atribuirMissao(missoesJogadores[i], missoes, TOTAL_MISSOES);
        printf("\nMissao do Jogador %d:\n", i + 1);
        exibirMissao(missoesJogadores[i]);
    }

    int vencedor = -1;
    int turno = 1;
    char continuar = 'S';

    // Loop principal do jogo
    while (vencedor == -1 && (continuar == 'S' || continuar == 's')) {
        printf("\n========== TURNO %d ==========\n", turno);
        exibirMapa(mapa, MAX_TERRITORIOS);

        // Simula um ataque simples
        int indiceAtacante, indiceDefensor;
        printf("\nEscolha o territorio atacante (0 a %d): ", MAX_TERRITORIOS - 1);
        scanf_s("%d", &indiceAtacante);
        limparBufferEntrada();

        printf("Escolha o territorio defensor (0 a %d): ", MAX_TERRITORIOS - 1);
        scanf_s("%d", &indiceDefensor);
        limparBufferEntrada();

        if (indiceAtacante >= 0 && indiceAtacante < MAX_TERRITORIOS &&
            indiceDefensor >= 0 && indiceDefensor < MAX_TERRITORIOS) {
            atacar(&mapa[indiceAtacante], &mapa[indiceDefensor]);
        }
        else {
            printf("Indices invalidos!\n");
        }

        // Verifica se algum jogador cumpriu sua missão
        for (int i = 0; i < MAX_JOGADORES; i++) {
            if (verificarMissao(missoesJogadores[i], mapa, MAX_TERRITORIOS)) {
                vencedor = i;
                break;
            }
        }

        if (vencedor != -1) {
            printf("\n=== O Jogador %d venceu! ===\n", vencedor + 1);
            break;
        }

        printf("\nDeseja continuar o jogo? (S/N): ");
        scanf_s(" %c", &continuar, 1);
        limparBufferEntrada();
        turno++;
    }

    liberarMemoria(mapa, missoesJogadores);
    return 0;
}

// ---------------------------------------------
// Implementações das funções
// ---------------------------------------------

// Limpa o buffer de entrada
void limparBufferEntrada() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// Atribui uma missão aleatória ao jogador
void atribuirMissao(char* destino, const char* missoes[], int totalMissoes) {
    int indice = rand() % totalMissoes;
    strcpy_s(destino, TAM_STRING, missoes[indice]);
}

// Exibe a missão do jogador
void exibirMissao(const char* missao) {
    printf("%s\n", missao);
}

// Verifica se a missão foi cumprida (exemplo simples)
int verificarMissao(const char* missao, Territorio* mapa, int tamanho) {
    if (strstr(missao, "20 tropas") != NULL) {
        int total = 0;
        for (int i = 0; i < tamanho; i++) {
            total += mapa[i].tropas;
        }
        return (total > 20);
    }
    else if (strstr(missao, "Vermelho") != NULL) {
        // Missão: eliminar todas as tropas da cor Vermelho
        for (int i = 0; i < tamanho; i++) {
            if (strcmp(mapa[i].cor, "Vermelho") == 0 && mapa[i].tropas > 0) {
                return 0;
            }
        }
        return 1;
    }
    else if (strstr(missao, "Azul") != NULL) {
        // Missão: conquistar 2 territórios da cor Azul
        int cont = 0;
        for (int i = 0; i < tamanho; i++) {
            if (strcmp(mapa[i].cor, "Azul") == 0)
                cont++;
        }
        return (cont >= 2);
    }
    else if (strstr(missao, "5 tropas") != NULL) {
        // Missão: manter 3 territórios com mais de 5 tropas
        int cont = 0;
        for (int i = 0; i < tamanho; i++) {
            if (mapa[i].tropas > 5)
                cont++;
        }
        return (cont >= 3);
    }
    return 0;
}

// Simula um ataque entre territórios
void atacar(Territorio* atacante, Territorio* defensor) {
    if (strcmp(atacante->cor, defensor->cor) == 0) {
        printf("Nao e possivel atacar territorios da mesma cor!\n");
        return;
    }

    int dadoAtacante = rand() % 6 + 1;
    int dadoDefensor = rand() % 6 + 1;

    printf("\nAtaque: %s (%d tropas) rolou %d\n", atacante->nome, atacante->tropas, dadoAtacante);
    printf("Defesa: %s (%d tropas) rolou %d\n", defensor->nome, defensor->tropas, dadoDefensor);

    if (dadoAtacante > dadoDefensor) {
        printf("Atacante venceu a batalha!\n");
        strcpy_s(defensor->cor, sizeof(defensor->cor), atacante->cor);
        defensor->tropas = atacante->tropas / 2;
        atacante->tropas /= 2;
    }
    else {
        printf("Defensor resistiu! Atacante perde 1 tropa.\n");
        if (atacante->tropas > 0)
            atacante->tropas--;
    }
}

// Exibe o mapa completo
void exibirMapa(const Territorio* mapa, int tamanho) {
    printf("\n----- MAPA ATUAL -----\n");
    for (int i = 0; i < tamanho; i++) {
        printf("[%d] %-12s | Cor: %-8s | Tropas: %d\n",
            i, mapa[i].nome, mapa[i].cor, mapa[i].tropas);
    }
}

// Libera toda a memória alocada
void liberarMemoria(Territorio* mapa, char** missoesJogadores) {
    free(mapa);
    for (int i = 0; i < MAX_JOGADORES; i++) {
        free(missoesJogadores[i]);
    }
    free(missoesJogadores);
    printf("\nMemoria liberada com sucesso!\n");
}
