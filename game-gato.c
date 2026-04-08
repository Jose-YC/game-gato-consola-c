#include <stdio.h>
#include <stdlib.h>
#include <time.h>

char tablero [3][3];

void CrearTablero(){
    for (int i = 0; i < 3; i++){
        for (int j = 0; j < 3; j++){
            tablero[i][j] = ' ';
        };
    };
};

void DibujarTutorial() {
    int casilla = 0;
    for (int i = 0; i < 3; i++){
        for (int j = 0; j < 3; j++){
            printf(j < 2 ? " %d |" : " %d ", (casilla + 1 ));
            casilla ++;
        };
        
        printf("\n");
        if (i < 2)
            printf(" --|---|--\n");
    }
    
};

void DibujarTablero(){
    for (int i = 0; i < 3; i++) {
        printf("  %c | %c | %c \n", tablero[i][0], tablero[i][1], tablero[i][2]);
        if (i < 2)
            printf(" ---|---|---\n");
    };
};

int ValidarCasilla(int casilla) {
    int fila = (casilla - 1) / 3;
    int col  = (casilla - 1) % 3;
    return tablero[fila][col] == ' ';
}

void AplicarCasilla(int casilla, char valor) {
    int fila = (casilla - 1) / 3;  
    int col  = (casilla - 1) % 3;
    tablero[fila][col] = valor;
}

void JugadorMaquina(){
    srand(time(NULL));
    int casilla = -1;
    int valido = 0;

    while (valido == 0){
        casilla = rand()%10 + 1;
        if (casilla < 0 || casilla > 9 || !ValidarCasilla(casilla)){
            valido = 0;
            continue;
        }
        
        valido = 1;
    }

    AplicarCasilla(casilla, 'O');
    printf("La maquina eligio la casilla %d\n", casilla);
};

void JugadorNormal(){
    int casilla= 0;
    int valido = 0;
    while (valido == 0){
        printf("Elije la casilla a marcar\n> ");
        scanf("%d", &casilla);
        if (casilla < 0 || casilla > 9 || !ValidarCasilla(casilla)){
            printf("Esta casilla no se puede seleccionar\n");
            valido = 0;
            continue;
        }
        
        AplicarCasilla(casilla, 'X');
        valido = 1;
    }
    
};

int ValidarGanador(char ficha){
    for (int i = 0; i < 3; i++)
    {
        if (tablero[i][0] == ficha && tablero[i][1] == ficha && tablero[i][2] == ficha)
            return 1;

        if (tablero[0][i] == ficha && tablero[1][i] == ficha && tablero[2][i] == ficha)
            return 1;
    };

    if (tablero[0][2]==ficha && tablero[1][1]==ficha && tablero[2][0]==ficha) return 1;
    if (tablero[0][0]==ficha && tablero[1][1]==ficha && tablero[2][2]==ficha) return 1;

    return 0;
};

int ValidarEmpate(){
    for (int i = 0; i < 3; i++){
        for (int j = 0; j < 3; j++){
            if (tablero[i][j] == ' ')
                return 0;
        };
    };

    return 1;
};

void Jugar() {
    srand(time(NULL));
    int jugador = rand()%2;

    jugador == 0 ? printf("Empieza la maquina\n") : printf("Empieza el jugador\n");

    for (int i = 0; i < 9; i++) {

        if (jugador == 0){
            printf("Turno de la Maquina\n");
            JugadorMaquina();
            DibujarTablero();
            if (ValidarGanador('O')){
                printf("╔══════════════════════╗\n");
                printf("║   LA MAQUINA GANO    ║\n");
                printf("╚══════════════════════╝\n");
                return; 
            };
            jugador = 1;
        }
        else if (jugador == 1){  
            printf("Turno del Jugador\n");
            JugadorNormal();
            DibujarTablero();
            if (ValidarGanador('X')){
                printf("╔════════════════════════════╗\n");
                printf("║  ¡GANASTE! ¡FELICIDADES!   ║\n");
                printf("╚════════════════════════════╝\n");
                return;
            };
            jugador = 0;
        };

       
        if (ValidarEmpate()){
            printf("╔══════════════════════╗\n");
            printf("║       EMPATE         ║\n");
            printf("╚══════════════════════╝\n");
            return;
        };
    };
};

void Menu() {
    int res= 0;
    printf("\n╔══════════════════════════════════════════════╗\n");
    printf("║           TRES EN RAYA vs Maquina              ║\n");
    printf("╠════════════════════════════════════════════════╣\n");
    printf("║  Reglas del juego:                             ║\n");
    printf("║  1) Fichas: X (jugador) y O (maquina)          ║\n");
    printf("║  2) Gana quien alinee 3 fichas                 ║\n");
    printf("║  3) Sin ganador en 9 turnos = empate           ║\n");
    printf("║  4) El turno inicial es al azar                ║\n");
    printf("║  5) Diviertete!                                ║\n");
    printf("╠════════════════════════════════════════════════╣\n");
    printf("║  Posiciones del tablero:                       ║\n");
    printf("╚════════════════════════════════════════════════╝\n");
    DibujarTutorial();

    printf("\n¿Deseas jugar? 1) Si   2) No\n> ");
    scanf("%d", &res);


    if (res == 1) {
        Jugar();
    } else {
        printf("¡Hasta luego!\n");
    }
    
};

int main () {
    CrearTablero();
    Menu();

    return 0;
}