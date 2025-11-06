#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TAMANHO 5
#define NAVIOS 3

void inicializar_tabuleiro(char tabuleiro[TAMANHO][TAMANHO]) {
    for (int i = 0; i < TAMANHO; i++) {
        for (int j = 0; j < TAMANHO; j++) {
            tabuleiro[i][j] = '~';
        }
    }
}

void mostrar_tabuleiro(char tabuleiro[TAMANHO][TAMANHO]) {
    printf("  ");
    for (int i = 0; i < TAMANHO; i++) {
        printf("%d ", i);
    }
    printf("\n");

    for (int i = 0; i < TAMANHO; i++) {
        printf("%d ", i);
        for (int j = 0; j < TAMANHO; j++) {
            printf("%c ", tabuleiro[i][j]);
        }
        printf("\n");
    }
}

void posicionar_navios_jogador(char tabuleiro[TAMANHO][TAMANHO]) {
    int linha, coluna;
    printf("Posicione seus %d navios. Digite a linha e a coluna separadas por um espaco (ex: 1 2).\n", NAVIOS);
    for (int i = 0; i < NAVIOS; i++) {
        printf("Navio %d: ", i + 1);
        
        if (scanf("%d %d", &linha, &coluna) != 2) {
            printf("Entrada invalida. Por favor, digite apenas numeros.\n");
            while (getchar() != '\n');
            i--;
            continue;
        }

        if (linha < 0 || linha >= TAMANHO || coluna < 0 || coluna >= TAMANHO || tabuleiro[linha][coluna] == 'N') {
            printf("Posicao invalida ou ja ocupada. Tente novamente.\n");
            i--;
        } else {
            tabuleiro[linha][coluna] = 'N';
        }
    }
}

void posicionar_navios_computador(char tabuleiro[TAMANHO][TAMANHO]) {
    int linha, coluna;
    srand(time(NULL));

    for (int i = 0; i < NAVIOS; i++) {
        linha = rand() % TAMANHO;
        coluna = rand() % TAMANHO;

        if (tabuleiro[linha][coluna] == 'N') {
            i--;
        } else {
            tabuleiro[linha][coluna] = 'N';
        }
    }
}

int main() {
    char tabuleiro_jogador[TAMANHO][TAMANHO];
    char tabuleiro_computador[TAMANHO][TAMANHO];
    char tabuleiro_ataque[TAMANHO][TAMANHO];

    int acertos_jogador = 0;
    int acertos_computador = 0;
    int linha, coluna;

    inicializar_tabuleiro(tabuleiro_jogador);
    inicializar_tabuleiro(tabuleiro_computador);
    inicializar_tabuleiro(tabuleiro_ataque);

    printf("--- Batalha Naval ---\n");

    mostrar_tabuleiro(tabuleiro_jogador);
    posicionar_navios_jogador(tabuleiro_jogador);

    posicionar_navios_computador(tabuleiro_computador);

    printf("\n--- O Jogo Comecou! ---\n");

    while (acertos_jogador < NAVIOS && acertos_computador < NAVIOS) {
        printf("\nSeu turno. Tabuleiro do oponente:\n");
        mostrar_tabuleiro(tabuleiro_ataque);
        printf("Digite a linha e a coluna para atirar (ex: 3 1): ");
        scanf("%d %d", &linha, &coluna);

        if (linha < 0 || linha >= TAMANHO || coluna < 0 || coluna >= TAMANHO) {
            printf("Tiro fora do tabuleiro! Tente de novo.\n");
            continue;
        }

        if (tabuleiro_computador[linha][coluna] == 'N') {
            printf("Voce acertou um navio!\n");
            tabuleiro_ataque[linha][coluna] = 'X';
            tabuleiro_computador[linha][coluna] = 'X';
            acertos_jogador++;
        } else if (tabuleiro_ataque[linha][coluna] != '~') {
            printf("Voce ja atirou ai. Tente de novo.\n");
        }
        else {
            printf("Tiro na agua!\n");
            tabuleiro_ataque[linha][coluna] = 'O';
        }

        if (acertos_jogador == NAVIOS) {
            break;
        }

        printf("\nTurno do Computador...\n");
        do {
            linha = rand() % TAMANHO;
            coluna = rand() % TAMANHO;
        } while (tabuleiro_jogador[linha][coluna] == 'X' || tabuleiro_jogador[linha][coluna] == 'O');

        if (tabuleiro_jogador[linha][coluna] == 'N') {
            printf("O computador acertou um de seus navios!\n");
            tabuleiro_jogador[linha][coluna] = 'X';
            acertos_computador++;
        } else {
            printf("O computador atirou na agua.\n");
            tabuleiro_jogador[linha][coluna] = 'O';
        }

        printf("Seu tabuleiro:\n");
        mostrar_tabuleiro(tabuleiro_jogador);
    }

    printf("\n--- Fim de Jogo ---\n");
    if (acertos_jogador == NAVIOS) {
        printf("Parabens! Voce venceu!\n");
    } else {
        printf("Que pena! O computador venceu.\n");
    }

    return 0;
}
