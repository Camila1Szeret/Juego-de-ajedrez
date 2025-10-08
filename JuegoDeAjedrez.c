/*
 ============================================================================
 Name        : JuegoDeAjedrez.c
 Author      : Szeret
 Version     :
 Copyright   : Your copyright notice
 Description : Hello World in C, Ansi-style
 ============================================================================
 */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TAB 8

//movimientos del caballito
int movX[8] = {2, 1, -1, -2, -2, -1, 1, 2};
int movY[8] = {1, 2, 2, 1, -1, -2, -2, -1};

//el tablero resalta los movimientos posbles
void mostrarTablero(int tablero[TAB][TAB], int xCab, int yCab, int resaltar[8]) {
    char letras[] = "ABCDEFGH";
    printf("\n   A  B  C  D  E  F  G  H\n");
    for (int y = 0; y < TAB; y++) {
        printf("%d ", y+1);
        for (int x = 0; x < TAB; x++) {
            int esResaltar = 0;
            for (int i = 0; i < 8; i++) {
                if (resaltar[i] == 1 && xCab + movX[i] == x && yCab + movY[i] == y) {
                    esResaltar = 1;
                    break;
                }
            }

            if (x == xCab && y == yCab)
                printf(" C ");
            else if (tablero[y][x] == 0 && esResaltar)
                printf(" * "); // movimiento posible
            else if (tablero[y][x] == 0)
                printf(" . "); // casilla libre
            else
                printf("%2d ", tablero[y][x]); // casilla visitada
        }
        printf("\n");
    }
}

//contador de movimientos validos
int contarMovimientos(int tablero[TAB][TAB], int x, int y) {
    int cont = 0;
    for (int i = 0; i < 8; i++) {
        int nx = x + movX[i];
        int ny = y + movY[i];
        if (nx >= 0 && nx < TAB && ny >= 0 && ny < TAB && tablero[ny][nx] == 0)
            cont++;
    }
    return cont;
}

void mostrarOpciones(int tablero[TAB][TAB], int x, int y, int opciones[8]) {
    printf("\nMovimientos posibles:\n");
    char letras[] = "ABCDEFGH";
    for (int i = 0; i < 8; i++) {
        int nx = x + movX[i];
        int ny = y + movY[i];
        if (nx >= 0 && nx < TAB && ny >= 0 && ny < TAB && tablero[ny][nx] == 0) {
            printf("%d) %c%d  ", i+1, letras[nx], ny+1);
            opciones[i] = 1;
        } else {
            opciones[i] = 0;
        }
    }
    printf("\n");
}

int main() {
    int tablero[TAB][TAB] = {0};
    int xCab, yCab;
    int contadorMov = 1;
    int historialX[64], historialY[64]; // para retroceder
    int totalMovimientos = 0;

    srand(time(NULL));
    xCab = rand() % TAB;
    yCab = rand() % TAB;
    tablero[yCab][xCab] = contadorMov;
    historialX[contadorMov-1] = xCab;
    historialY[contadorMov-1] = yCab;

    printf("Bienvenido al Juego Avanzado del Caballo!\n");

    while (1) {
        int resaltar[8];
        for(int i=0;i<8;i++) resaltar[i]=0;

        mostrarTablero(tablero, xCab, yCab, resaltar);
        mostrarOpciones(tablero, xCab, yCab, resaltar);

        if (contarMovimientos(tablero, xCab, yCab) == 0) {
            if (contadorMov == 64)
                printf("\n¡Felicidades! Has recorrido todas las casillas.\n");
            else
                printf("\n¡No hay más movimientos posibles! Juego terminado.\n");
            printf("Total de movimientos realizados: %d\n", totalMovimientos);
            printf("Porcentaje del tablero visitado: %.2f%%\n", contadorMov*100.0/64);
            break;
        }

        int eleccion;
        printf("Elige un movimiento (1-8) o 0 para retroceder: ");
        scanf("%d", &eleccion);

        if (eleccion == 0) {
            if (contadorMov > 1) {

                tablero[yCab][xCab] = 0;
                contadorMov--;
                xCab = historialX[contadorMov-1];
                yCab = historialY[contadorMov-1];
                printf("Retrocediste un movimiento.\n");
                totalMovimientos++;
            } else {
                printf("No puedes retroceder más.\n");
            }
            continue;
        }

        if (eleccion < 1 || eleccion > 8 || resaltar[eleccion-1] == 0) {
            printf("Movimiento invalido, intenta otra vez.\n");
            continue;
        }

        xCab += movX[eleccion-1];
        yCab += movY[eleccion-1];
        contadorMov++;
        totalMovimientos++;
        tablero[yCab][xCab] = contadorMov;
        historialX[contadorMov-1] = xCab;
        historialY[contadorMov-1] = yCab;

        if (contadorMov == 64) {
            mostrarTablero(tablero, xCab, yCab, resaltar);
            printf("\n¡Felicidades! Has recorrido todas las casillas.\n");
            printf("Total de movimientos realizados: %d\n", totalMovimientos);
            break;
        }
    }

    return 0;
}

