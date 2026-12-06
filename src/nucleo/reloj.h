#ifndef RELOJ_H
#define RELOJ_H

// Fecha y hora en la esquina superior derecha. Se actualiza mientras se
// espera una tecla, solo cuando cambia el segundo, y deja el cursor donde estaba
void actualizarReloj(int forzar){
    static SYSTEMTIME anterior = {0};
    SYSTEMTIME ahora;
    CONSOLE_SCREEN_BUFFER_INFO info;
    HANDLE consola = GetStdHandle(STD_OUTPUT_HANDLE);

    GetLocalTime(&ahora);
    if(!forzar && ahora.wSecond == anterior.wSecond && ahora.wMinute == anterior.wMinute &&
       ahora.wHour == anterior.wHour && ahora.wDay == anterior.wDay)
        return;
    anterior = ahora;
    if(!GetConsoleScreenBufferInfo(consola, &info))
        return;

    gotoxy(65, 1);
    printf("%s%02d/%02d/%04d%s", CIAN, ahora.wDay, ahora.wMonth, ahora.wYear, RESET);
    gotoxy(66, 2);
    printf("%s%02d:%02d:%02d%s", BLANCO, ahora.wHour, ahora.wMinute, ahora.wSecond, RESET);
    fflush(stdout);

    // el campo que se estaba escribiendo sigue igual
    SetConsoleTextAttribute(consola, info.wAttributes);
    SetConsoleCursorPosition(consola, info.dwCursorPosition);
}

#endif
