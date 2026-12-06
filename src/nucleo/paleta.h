#ifndef PALETA_H
#define PALETA_H

// Colores de la consola y del logo
COLORREF paletaOriginal[16];    // colores que tenia la consola, para devolverlos al salir
int paletaGuardada = 0;

// Cambia la paleta de la consola por la de la marca
void aplicarPaleta(void){
    HANDLE consola = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFOEX info;
    int i;

    info.cbSize = sizeof(info);
    if(!GetConsoleScreenBufferInfoEx(consola, &info))
        return;
    if(!paletaGuardada){
        for(i = 0; i < 16; i++)
            paletaOriginal[i] = info.ColorTable[i];
        paletaGuardada = 1;
    }
    info.ColorTable[0] = RGB(12, 23, 49);
    info.ColorTable[1] = RGB(24, 79, 196);
    info.ColorTable[2] = RGB(20, 35, 68);
    info.ColorTable[3] = RGB(12, 109, 240);
    info.ColorTable[5] = RGB(5, 55, 170);
    info.ColorTable[7] = RGB(227, 234, 251);
    info.ColorTable[8] = RGB(177, 196, 225);
    info.ColorTable[9] = RGB(86, 106, 145);
    info.ColorTable[10] = RGB(61, 220, 151);
    info.ColorTable[11] = RGB(112, 169, 255);
    info.ColorTable[12] = RGB(255, 107, 129);
    info.ColorTable[14] = RGB(255, 197, 61);
    info.ColorTable[15] = RGB(244, 247, 255);
    // Windows achica la ventana una fila y una columna al guardar la paleta
    info.srWindow.Right++;
    info.srWindow.Bottom++;
    SetConsoleScreenBufferInfoEx(consola, &info);
}

// Devuelve a la consola los colores que tenia (por si el programa se abrio
// desde una terminal que se sigue usando)
void restaurarPaleta(void){
    HANDLE consola = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFOEX info;
    int i;

    if(!paletaGuardada)
        return;
    info.cbSize = sizeof(info);
    if(!GetConsoleScreenBufferInfoEx(consola, &info))
        return;
    for(i = 0; i < 16; i++)
        info.ColorTable[i] = paletaOriginal[i];
    info.srWindow.Right++;
    info.srWindow.Bottom++;
    SetConsoleScreenBufferInfoEx(consola, &info);
}

#endif
