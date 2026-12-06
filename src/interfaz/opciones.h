#ifndef OPCIONES_H
#define OPCIONES_H

typedef enum {
    OPCION_NORMAL,
    OPCION_SECUNDARIA
} EstiloOpcion;

typedef struct {
    int fila, col, ancho, alta;
    EstiloOpcion estilo;
} PosicionOpcion;

// Dibuja el boton y marca el foco
void opcionUI(int fila, int col, int ancho, int alta, char *texto, int activa, EstiloOpcion estilo){
    char *borde = activa ? CIAN : BORDE;
    char *letra = activa ? CIAN NEGRITA : estilo == OPCION_SECUNDARIA ? GRIS : BLANCO;
    int disponible = ancho - 4;
    int margen = largoTexto(texto) >= disponible ? 0 : (disponible - largoTexto(texto)) / 2;
    if(alta){
        bordeUI(fila, col, ancho, "╭", "╮", borde);
        bordeUI(fila + 2, col, ancho, "╰", "╯", borde);
        fila++;
    }
    gotoxy(col, fila);
    printf("%s%s%s %*s", borde, alta ? "│" : "[", letra, margen, "");
    escribirAncho(texto, disponible - margen);
    printf(" %s%s%s", RESET, borde, alta ? "│" : "]");
    printf("%s", RESET);
}

// Navega por las opciones en orden de filas
int menuDistribuido(const PosicionOpcion posiciones[], char *op[], int n, int columnas, int *sel){
    int i, k, anterior = -1;

    if(*sel < 0 || *sel >= n)
        *sel = 0;
    while(1){
        for(i = 0; i < n; i++){
            const PosicionOpcion *p = &posiciones[i];
            if(anterior < 0 || i == anterior || i == *sel)
                opcionUI(p->fila, p->col, p->ancho, p->alta, op[i], i == *sel, p->estilo);
        }
        anterior = *sel;
        k = obtenerTecla();
        if(k == TECLA_ARRIBA && *sel >= columnas)
            *sel -= columnas;
        else if(k == TECLA_ABAJO && *sel + columnas < n)
            *sel += columnas;
        else if(k == TECLA_IZQUIERDA && *sel % columnas > 0)
            (*sel)--;
        else if(k == TECLA_DERECHA && *sel % columnas < columnas - 1 && *sel + 1 < n)
            (*sel)++;
        else if(k == TECLA_TAB)
            *sel = (*sel + 1) % n;
        else if(k == TECLA_ENTER)
            return *sel;
        else if(k == TECLA_ESC)
            return -1;
    }
}

// Acomoda los menus de cada modulo
int menuVertical(int fila, char *op[], int n, int *sel){
    int i, columnas, filas, alta, paso, ancho, col;

    if(n <= 0)
        return -1;
    PosicionOpcion posiciones[n];
    columnas = n <= 3 && fila + 4 * n - 2 <= FILA_ESTADO ? 1 : 2;
    filas = (n + columnas - 1) / columnas;
    alta = fila + 4 * filas - 2 <= FILA_ESTADO;
    paso = alta ? 4 : 2;
    ancho = columnas == 1 ? 44 : 32;
    col = columnas == 1 ? 18 : 6;
    for(i = 0; i < n; i++){
        posiciones[i] = (PosicionOpcion){fila + i / columnas * paso, col + i % columnas * 36,
                                       ancho, alta, OPCION_NORMAL};
        if(strcmp(op[i], "Volver") == 0)
            posiciones[i].estilo = OPCION_SECUNDARIA;
    }
    return menuDistribuido(posiciones, op, n, columnas, sel);
}

// Acomoda los botones de un formulario en una fila
int botones(int fila, char *b[], int n, int sel){
    int i, col, ancho = 16, total;

    if(n <= 0)
        return -1;
    PosicionOpcion posiciones[n];
    for(i = 0; i < n; i++)
        if(largoTexto(b[i]) + 6 > ancho)
            ancho = largoTexto(b[i]) + 6;
    if(ancho * n + (n - 1) * 3 > 74)
        ancho = (74 - (n - 1) * 3) / n;
    total = ancho * n + (n - 1) * 3;
    col = (CONSOLA_ANCHO - total) / 2;
    limpiarFilas(fila, fila + 2);
    for(i = 0; i < n; i++)
        posiciones[i] = (PosicionOpcion){fila, col + i * (ancho + 3), ancho, 1, OPCION_NORMAL};
    return menuDistribuido(posiciones, b, n, n, &sel);
}

// Deja Cancelar seleccionado al abrir
int confirmar(int fila, char *si, char *no){
    char *b[] = {si, no};
    return botones(fila, b, 2, 1) == 0;
}

#endif
