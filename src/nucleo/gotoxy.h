#ifndef GOTOXY_H
#define GOTOXY_H

// Posicion del cursor y limpieza de la pantalla

// Tamano del area de trabajo del sistema (columnas y filas)
#define CONSOLA_ANCHO 80
#define CONSOLA_ALTO 25

// Esquina donde empieza el area de trabajo dentro de la ventana. La ventana
// ocupa toda la pantalla y el area de 80 x 26 se dibuja centrada en ella
int consolaOrigenX = 0, consolaOrigenY = 0;

// Copia de lo que se ve en pantalla. Se guarda antes de esperar cada tecla
// para poder redibujarla si la ventana cambia de tamano (por ejemplo con F11)
CHAR_INFO vistaGuardada[CONSOLA_ANCHO * (CONSOLA_ALTO + 1)];
COORD cursorGuardado;
WORD atributosGuardados;
int existeVistaGuardada = 0;

void guardarVista(void){
    HANDLE consola = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO info;
    COORD dimensiones = {CONSOLA_ANCHO, CONSOLA_ALTO + 1}, origen = {0, 0};
    SMALL_RECT area;

    area.Left = consolaOrigenX;
    area.Top = consolaOrigenY;
    area.Right = consolaOrigenX + CONSOLA_ANCHO - 1;
    area.Bottom = consolaOrigenY + CONSOLA_ALTO;
    fflush(stdout);
    if(GetConsoleScreenBufferInfo(consola, &info) &&
       ReadConsoleOutputW(consola, vistaGuardada, dimensiones, origen, &area)){
        cursorGuardado.X = info.dwCursorPosition.X - consolaOrigenX;
        cursorGuardado.Y = info.dwCursorPosition.Y - consolaOrigenY;
        atributosGuardados = info.wAttributes;
        existeVistaGuardada = 1;
    }
}

// Mueve el cursor a la columna x y la fila y del area de trabajo
void gotoxy(int x, int y){
    COORD posicion;
    posicion.X = x + consolaOrigenX;
    posicion.Y = y + consolaOrigenY;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), posicion);
}

// Borra toda la pantalla escribiendo espacios en toda la consola
// (es mas rapido que system("cls"), que abre otro programa cada vez)
void limpiarPantalla(void){
    HANDLE consola = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO info;
    COORD inicio = {0, 0};
    DWORD escritos, celdas;

    GetConsoleScreenBufferInfo(consola, &info);
    celdas = info.dwSize.X * info.dwSize.Y;
    FillConsoleOutputCharacter(consola, ' ', celdas, inicio, &escritos);
    FillConsoleOutputAttribute(consola, info.wAttributes, celdas, inicio, &escritos);
    SetConsoleCursorPosition(consola, inicio);
    existeVistaGuardada = 0;
}

// Muestra (1) u oculta (0) el cursor parpadeante
void mostrarCursor(int visible){
    CONSOLE_CURSOR_INFO cursor;
    cursor.dwSize = 10;
    cursor.bVisible = visible;
    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursor);
}

#endif
