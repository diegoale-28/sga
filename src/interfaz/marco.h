#ifndef MARCO_H
#define MARCO_H

// Marco de la pantalla y cajas con esquinas redondeadas

// Fila donde va la linea que separa el titulo del resto de la pantalla
#define FILA_DIVISION 4

// Arma una fila del marco: esquina izquierda, relleno y esquina derecha
void filaMarco(int fila, char *izq, char *relleno, char *der){
    char linea[400];
    int i;

    strcpy(linea, izq);
    for(i = 1; i < CONSOLA_ANCHO - 1; i++)
        strcat(linea, relleno);
    strcat(linea, der);

    gotoxy(0, fila);
    printf("%s%s%s", BORDE, linea, RESET);
}

// Contorno de toda la pantalla con la division debajo del titulo
void dibujarMarco(void){
    int fila;

    filaMarco(0, "╭", "─", "╮");
    for(fila = 1; fila < CONSOLA_ALTO - 1; fila++){
        if(fila == FILA_DIVISION)
            filaMarco(fila, "├", "─", "┤");
        else
            filaMarco(fila, "│", " ", "│");
    }
    filaMarco(CONSOLA_ALTO - 1, "╰", "─", "╯");
}

// Linea horizontal de una caja de "ancho" columnas: esquina, rayas y esquina
void bordeUI(int fila, int col, int ancho, char *izq, char *der, char *color){
    int i;

    gotoxy(col, fila);
    printf("%s%s", color, izq);
    for(i = 0; i < ancho - 2; i++)
        printf("─");
    printf("%s%s", der, RESET);
}

// Caja completa desde (fila, col) con "ancho" columnas y "alto" filas
// Por dentro queda vacia
void caja(int fila, int col, int ancho, int alto, char *color){
    int f;

    bordeUI(fila, col, ancho, "╭", "╮", color);
    for(f = fila + 1; f < fila + alto - 1; f++){
        gotoxy(col, f);
        printf("%s│%*s│%s", color, ancho - 2, "", RESET);
    }
    bordeUI(fila + alto - 1, col, ancho, "╰", "╯", color);
}

// Igual que caja(), pero por dentro lleva el color de tarjeta. Todo lo que se
// escriba adentro debe usar tambien FONDO_TARJETA para que no se rompa el fondo
void cajaTarjeta(int fila, int col, int ancho, int alto, char *color){
    int f;

    bordeUI(fila, col, ancho, "╭", "╮", color);
    for(f = fila + 1; f < fila + alto - 1; f++){
        gotoxy(col, f);
        printf("%s│%s%*s%s%s│%s", color, FONDO_TARJETA, ancho - 2, "", RESET, color, RESET);
    }
    bordeUI(fila + alto - 1, col, ancho, "╰", "╯", color);
}

#endif
