#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TAMANHO_TABULEIRO 10
#define NUM_NAVIOS 5
#define TAMANHO_NAVIO 5

// Funções do jogo
void inicializar_tabuleiro(char tabuleiro[TAMANHO_TABULEIRO][TAMANHO_TABULEIRO]);
void exibir_tabuleiro(char tabuleiro[TAMANHO_TABULEIRO][TAMANHO_TABULEIRO], int revelar_navios);
void posicionar_navios(char tabuleiro[TAMANHO_TABULEIRO][TAMANHO_TABULEIRO]);
int fazer_jogada(char tabuleiro[TAMANHO_TABULEIRO][TAMANHO_TABULEIRO], int linha, int coluna);
int contar_navios_restantes(char tabuleiro[TAMANHO_TABULEIRO][TAMANHO_TABULEIRO]);

int main() {
    char tabuleiro[TAMANHO_TABULEIRO][TAMANHO_TABULEIRO];
    int jogadas = 0;

    srand(time(NULL));

    inicializar_tabuleiro(tabuleiro);
    posicionar_navios(tabuleiro);

    printf("Bem-vindo ao Batalha Naval Simulador!\n");
    printf("Tabuleiro inicial (com navios posicionados):\n");
    exibir_tabuleiro(tabuleiro, 1); // Exibe o tabuleiro com os navios para o simulador

    printf("\nIniciando simulação de ataques...\n");
    while (contar_navios_restantes(tabuleiro) > 0) {
        int linha = rand() % TAMANHO_TABULEIRO;
        int coluna = rand() % TAMANHO_TABULEIRO;

        printf("\nAtacando em (%d, %d)... ", linha, coluna);

        if (fazer_jogada(tabuleiro, linha, coluna)) {
            printf("Acertou um navio!\n");
        } else {
            printf("Acertou a água.\n");
        }
        jogadas++;

        printf("Tabuleiro atual:\n");
        exibir_tabuleiro(tabuleiro, 0); // Exibe o tabuleiro sem revelar os navios
    }

    printf("\nParabéns! Todos os navios foram afundados em %d jogadas!\n", jogadas);

    return 0;
}

void inicializar_tabuleiro(char tabuleiro[TAMANHO_TABULEIRO][TAMANHO_TABULEIRO]) {
    for (int i = 0; i < TAMANHO_TABULEIRO; i++) {
        for (int j = 0; j < TAMANHO_TABULEIRO; j++) {
            tabuleiro[i][j] = '~';
        }
    }
}

void exibir_tabuleiro(char tabuleiro[TAMANHO_TABULEIRO][TAMANHO_TABULEIRO], int revelar_navios) {
    printf("  ");
    for (int i = 0; i < TAMANHO_TABULEIRO; i++) {
        printf("%d ", i);
    }
    printf("\n");

    for (int i = 0; i < TAMANHO_TABULEIRO; i++) {
        printf("%d ", i);
        for (int j = 0; j < TAMANHO_TABULEIRO; j++) {
            if (!revelar_navios && tabuleiro[i][j] == 'N') {
                printf("~ "); // Esconde os navios do oponente
            } else {
                printf("%c ", tabuleiro[i][j]);
            }
        }
        printf("\n");
    }
}

void posicionar_navios(char tabuleiro[TAMANHO_TABULEIRO][TAMANHO_TABULEIRO]) {
    for (int i = 0; i < NUM_NAVIOS; i++) {
        int posicionado = 0;
        while (!posicionado) {
            int orientacao = rand() % 2; // 0 = horizontal, 1 = vertical
            int linha_inicial, coluna_inicial;

            if (orientacao == 0) { // Horizontal
                linha_inicial = rand() % TAMANHO_TABULEIRO;
                coluna_inicial = rand() % (TAMANHO_TABULEIRO - TAMANHO_NAVIO + 1);
            } else { // Vertical
                linha_inicial = rand() % (TAMANHO_TABULEIRO - TAMANHO_NAVIO + 1);
                coluna_inicial = rand() % TAMANHO_TABULEIRO;
            }

            int colisao = 0;
            for (int k = 0; k < TAMANHO_NAVIO; k++) {
                int r = linha_inicial + (orientacao == 1 ? k : 0);
                int c = coluna_inicial + (orientacao == 0 ? k : 0);

                if (tabuleiro[r][c] == 'N') {
                    colisao = 1;
                    break;
                }
            }

            if (!colisao) {
                for (int k = 0; k < TAMANHO_NAVIO; k++) {
                    int r = linha_inicial + (orientacao == 1 ? k : 0);
                    int c = coluna_inicial + (orientacao == 0 ? k : 0);
                    tabuleiro[r][c] = 'N';
                }
                posicionado = 1;
            }
        }
    }
}

int fazer_jogada(char tabuleiro[TAMANHO_TABULEIRO][TAMANHO_TABULEIRO], int linha, int coluna) {
    if (tabuleiro[linha][coluna] == 'N') {
        tabuleiro[linha][coluna] = 'X'; // Acertou um navio
        return 1; // Acertou
    } else if (tabuleiro[linha][coluna] == '~') {
        tabuleiro[linha][coluna] = 'O'; // Acertou a água
    }
    return 0; // Errou
}

int contar_navios_restantes(char tabuleiro[TAMANHO_TABULEIRO][TAMANHO_TABULEIRO]) {
    int count = 0;
    for (int i = 0; i < TAMANHO_TABULEIRO; i++) {
        for (int j = 0; j < TAMANHO_TABULEIRO; j++) {
            if (tabuleiro[i][j] == 'N') {
                count++;
            }
        }
    }
    return count;
}