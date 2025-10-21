#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TAM 10
#define NAVES 3
#define LONG_NAVE 3

typedef struct {
    int fila;
    int col;
} Posicion;

void colocarNaves(char mapa[TAM][TAM], Posicion naves[NAVES][LONG_NAVE]) {
    for (int n = 0; n < NAVES; n++) {
        int colocado = 0;
        while (!colocado) {
            int fila = rand() % TAM;
            int col = rand() % TAM;
            int dir = rand() % 4;
            int valido = 1;
            for (int i = 0; i < LONG_NAVE; i++) {
                int f = fila, c = col;
                if (dir == 0) c += i;
                else if (dir == 1) f += i;
                else if (dir == 2) { f += i; c += i; }
                else if (dir == 3) { f -= i; c += i; }
                if (f < 0 || f >= TAM || c < 0 || c >= TAM || mapa[f][c] == 'N') {
                    valido = 0;
                    break;
                }
            }
            if (valido) {
                for (int i = 0; i < LONG_NAVE; i++) {
                    int f = fila, c = col;
                    if (dir == 0) c += i;
                    else if (dir == 1) f += i;
                    else if (dir == 2) { f += i; c += i; }
                    else if (dir == 3) { f -= i; c += i; }
                    mapa[f][c] = 'N';
                    naves[n][i].fila = f;
                    naves[n][i].col = c;
                }
                colocado = 1;
            }
        }
    }
}

void mostrarMapa(char mapa[TAM][TAM], int ocultar) {
    printf("   ");
    for (int j = 0; j < TAM; j++) printf("%2d", j);
    printf("\n");
    for (int i = 0; i < TAM; i++) {
        printf("%2d ", i);
        for (int j = 0; j < TAM; j++) {
            char c = mapa[i][j];
            if (ocultar && c == 'N') c = '-';
            printf("%c ", c);
        }
        printf("\n");
    }
}

int main() {
    srand((unsigned int)time(NULL));
    char mapaJugador[TAM][TAM], mapaBot[TAM][TAM];
    Posicion navesJugador[NAVES][LONG_NAVE], navesBot[NAVES][LONG_NAVE];
    int aciertosJugador = 0, aciertosBot = 0;

    for (int i = 0; i < TAM; i++)
        for (int j = 0; j < TAM; j++) {
            mapaJugador[i][j] = '-';
            mapaBot[i][j] = '-';
        }

    colocarNaves(mapaJugador, navesJugador);
    colocarNaves(mapaBot, navesBot);

    printf("=== HUNDIR LA FLOTA (Jugador vs Bot) ===\n");

    while (aciertosJugador < NAVES * LONG_NAVE && aciertosBot < NAVES * LONG_NAVE) {
        printf("\n--- Campo del BOT ---\n");
        mostrarMapa(mapaBot, 1);
        printf("\n--- Tu campo ---\n");
        mostrarMapa(mapaJugador, 0);

        int f, c;
        printf("\nTu disparo:\nFila: ");
        scanf_s("%d", &f);
        printf("Columna: ");
        scanf_s("%d", &c);
        if (f < 0 || f >= TAM || c < 0 || c >= TAM) continue;
        if (mapaBot[f][c] == 'X' || mapaBot[f][c] == 'O') continue;
        if (mapaBot[f][c] == 'N') {
            printf("Tocado!\n");
            mapaBot[f][c] = 'X';
            aciertosJugador++;
        }
        else {
            printf("Agua!\n");
            mapaBot[f][c] = 'O';
        }

        if (aciertosJugador == NAVES * LONG_NAVE) break;

        printf("\nTurno del BOT...\n");
        int fb, cb;
        do {
            fb = rand() % TAM;
            cb = rand() % TAM;
        } while (mapaJugador[fb][cb] == 'X' || mapaJugador[fb][cb] == 'O');
        if (mapaJugador[fb][cb] == 'N') {
            printf("El BOT ha acertado en (%d,%d)\n", fb, cb);
            mapaJugador[fb][cb] = 'X';
            aciertosBot++;
        }
        else {
            printf("El BOT ha fallado en (%d,%d)\n", fb, cb);
            mapaJugador[fb][cb] = 'O';
        }
    }

    if (aciertosJugador == NAVES * LONG_NAVE)
        printf("\nGanaste! Has hundido todas las naves enemigas.\n");
    else
        printf("\nPerdiste! El BOT hundió todas tus naves.\n");

    printf("\n--- Campo final del BOT ---\n");
    mostrarMapa(mapaBot, 0);
    printf("\n--- Tu campo final ---\n");
    mostrarMapa(mapaJugador, 0);

}
