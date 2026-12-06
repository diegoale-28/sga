#ifndef CARGA_H
#define CARGA_H

// Pantalla de carga: el icono del sistema, lo que se esta haciendo y una
// barra que se llena. Se usa al abrir el sistema, al iniciar y cerrar sesion
// y al exportar un acta

#define ESPERA_CARGA 300        // milisegundos minimos de una pantalla de carga
#define FILA_BARRA 22           // fila de la barra
#define COL_BARRA 25            // primera columna de la barra
#define ANCHO_BARRA 30          // largo de la barra en columnas

DWORD inicioCarga = 0;          // momento en que aparecio la pantalla de carga

// Dibuja la barra con "llenas" columnas en azul y el resto en gris
void dibujarBarra(int llenas){
    int i;

    gotoxy(COL_BARRA, FILA_BARRA);
    for(i = 0; i < ANCHO_BARRA; i++)
        printf("%s━", i < llenas ? CIAN : BORDE);
    printf("%s", RESET);
}

void pantallaCarga(char *txt){
    pantalla(NULL, NULL);
    dibujarIcono(6);
    centrar(20, NEGRITA BLANCO, txt);
    dibujarBarra(0);
    fflush(stdout);
    inicioCarga = GetTickCount();
}

// Llena la barra mientras pasa el tiempo minimo, para que la pantalla de
// carga se alcance a ver aunque el proceso termine antes
void finalizarCarga(int minimo){
    DWORD transcurrido = GetTickCount() - inicioCarga;

    while((int)transcurrido < minimo){
        dibujarBarra((int)(transcurrido * ANCHO_BARRA / minimo));
        actualizarReloj(0);
        fflush(stdout);
        Sleep(25);
        transcurrido = GetTickCount() - inicioCarga;
    }
    dibujarBarra(ANCHO_BARRA);
    fflush(stdout);
}

#endif
