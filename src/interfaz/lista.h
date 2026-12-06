#ifndef LISTA_H
#define LISTA_H

// Lista de registros dentro de una caja, de 10 en 10

#define LISTA_FILAS 10     // filas que se ven por pagina
#define LISTA_MAX 1300     // lineas maximas de una lista
#define LISTA_BYTES 200    // largo maximo de cada linea (las letras con acento ocupan 2 bytes)

// Lineas de la lista que se va a mostrar (se llenan antes de llamar a lista())
char LIN[LISTA_MAX][LISTA_BYTES];

// Muestra LIN[0] ... LIN[n-1] con el encabezado arriba. La fila elegida se
// rellena de azul. Se mueve con las flechas, Re Pag, Av Pag, Inicio y Fin
// Devuelve la linea elegida con Enter o -1 con Esc
int lista(char *encabezado, int n, int *cursor){
    int i, k, inicio;

    mostrarCursor(0);
    if(*cursor >= n)
        *cursor = n - 1;
    if(*cursor < 0)
        *cursor = 0;

    cajaTarjeta(9, 2, 76, 14, BORDE);
    gotoxy(3, 10);
    printf("%s%s%s ", FONDO_TARJETA, NEGRITA, CIAN);
    escribirAncho(encabezado, 72);
    printf(" %s", RESET);
    gotoxy(2, 11);
    printf("%s├%s", BORDE, FONDO_TARJETA);
    for(i = 0; i < 74; i++)
        printf("─");
    printf("%s%s┤%s", RESET, BORDE, RESET);

    while(1){
        inicio = (*cursor / LISTA_FILAS) * LISTA_FILAS;
        for(i = 0; i < LISTA_FILAS; i++){
            gotoxy(3, 12 + i);
            if(inicio + i >= n){
                printf("%s%74s%s", FONDO_TARJETA, "", RESET);
            }else if(inicio + i == *cursor){
                printf("%s%s%s ", FONDO_AZUL, NEGRITA, BLANCO);
                escribirAncho(LIN[inicio + i], 72);
                printf(" %s", RESET);
            }else{
                printf("%s%s ", FONDO_TARJETA, BLANCO);
                escribirAncho(LIN[inicio + i], 72);
                printf(" %s", RESET);
            }
        }
        if(n == 0)
            centrar(16, GRIS FONDO_TARJETA, "Sin registros");

        k = obtenerTecla();
        if(k == TECLA_ARRIBA && *cursor > 0)
            *cursor = *cursor - 1;
        else if(k == TECLA_ABAJO && *cursor < n - 1)
            *cursor = *cursor + 1;
        else if(k == TECLA_REPAG){
            *cursor = *cursor - LISTA_FILAS;
            if(*cursor < 0)
                *cursor = 0;
        }else if(k == TECLA_AVPAG){
            *cursor = *cursor + LISTA_FILAS;
            if(*cursor > n - 1)
                *cursor = n - 1;
            if(*cursor < 0)
                *cursor = 0;
        }else if(k == TECLA_INICIO)
            *cursor = 0;
        else if(k == TECLA_FIN && n > 0)
            *cursor = n - 1;
        else if(k == TECLA_ENTER && n > 0)
            return *cursor;
        else if(k == TECLA_ESC)
            return -1;
    }
}

#endif
