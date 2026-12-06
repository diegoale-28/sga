#ifndef VENTANA_H
#define VENTANA_H

// Ventana del sistema: ocupa toda la pantalla, no se puede minimizar ni
// cambiar de tamano y con F11 pasa a pantalla completa y vuelve

int vistaCompleta = 0;          // 1 si esta en pantalla completa (F11)
int vistaPreparada = 0;         // 1 cuando la ventana ya se configuro
SMALL_RECT areaVisibleAnterior; // parte visible de la consola la ultima vez
int repitiendoVista = 0;        // 1 mientras se acomoda la ventana por segunda vez
int intentosBarras = 0;         // veces seguidas que se acomodo la ventana por las barras

// Quita los botones de minimizar y maximizar y no deja mover ni cambiar el
// tamano de la ventana
void bloquearVentana(void){
    HWND ventana = GetConsoleWindow();
    HMENU menu = GetSystemMenu(ventana, FALSE);
    LONG_PTR estilo = GetWindowLongPtr(ventana, GWL_STYLE);

    SetWindowLongPtr(ventana, GWL_STYLE, estilo & ~WS_MINIMIZEBOX & ~WS_MAXIMIZEBOX & ~WS_THICKFRAME);
    EnableMenuItem(menu, SC_MINIMIZE, MF_BYCOMMAND | MF_GRAYED);
    EnableMenuItem(menu, SC_MAXIMIZE, MF_BYCOMMAND | MF_GRAYED);
    EnableMenuItem(menu, SC_RESTORE, MF_BYCOMMAND | MF_GRAYED);
    EnableMenuItem(menu, SC_SIZE, MF_BYCOMMAND | MF_GRAYED);
    EnableMenuItem(menu, SC_MOVE, MF_BYCOMMAND | MF_GRAYED);
}

// Escala de la pantalla donde esta la ventana (1.0 = 100 %, 1.5 = 150 %)
// Windows agranda la letra de la consola segun esta escala, asi que hay que
// tenerla en cuenta al calcular cuantas celdas caben
typedef UINT (WINAPI *FuncionDpi)(HWND);

double escalaVentana(void){
    FuncionDpi dpiVentana = (FuncionDpi)(void *)GetProcAddress(GetModuleHandleA("user32.dll"), "GetDpiForWindow");
    UINT dpi = 96;

    if(dpiVentana != NULL)
        dpi = dpiVentana(GetConsoleWindow());
    if(dpi == 0)
        dpi = 96;
    return dpi / 96.0;
}

// Ajusta la fuente dejando espacio alrededor del marco
void ajustarFuente(HANDLE consola, RECT pantallaUtil){
    CONSOLE_FONT_INFOEX fuente = {0};
    COORD maximo;
    double escala = escalaVentana();
    int altura, limite;

    altura = (int)((pantallaUtil.bottom - pantallaUtil.top - 64) / (CONSOLA_ALTO + 1) / escala);
    limite = (int)((pantallaUtil.right - pantallaUtil.left - 32) / CONSOLA_ANCHO * 2 / escala);
    if(altura > limite)
        altura = limite;
    altura = altura * 95 / 100;
    if(altura < 8)
        altura = 8;

    fuente.cbSize = sizeof(fuente);
    fuente.FontFamily = FF_MODERN;
    fuente.FontWeight = FW_NORMAL;
    wcscpy(fuente.FaceName, L"Consolas");
    do{
        fuente.dwFontSize.Y = (SHORT)altura;
        fuente.dwFontSize.X = 0;
        SetCurrentConsoleFontEx(consola, FALSE, &fuente);
        maximo = GetLargestConsoleWindowSize(consola);
        if(maximo.X >= CONSOLA_ANCHO && maximo.Y >= CONSOLA_ALTO + 1)
            break;
    }while(--altura >= 8);
}

// Espera a que Windows termine de cambiar el tamano de la ventana
void esperarVentanaEstable(HANDLE consola){
    CONSOLE_SCREEN_BUFFER_INFO info;
    SMALL_RECT anterior = {-1, -1, -1, -1};
    int intento, estable = 0;

    for(intento = 0; intento < 8 && estable < 2; intento++){
        Sleep(30);
        if(!GetConsoleScreenBufferInfo(consola, &info))
            break;
        if(memcmp(&anterior, &info.srWindow, sizeof(anterior)) == 0)
            estable++;
        else
            estable = 0;
        anterior = info.srWindow;
    }
}

// Achica la letra si hace falta para que el area de 80 x 26 quepa completa
// y deja en *columnas y *filas las celdas visibles de la ventana
void medirVentana(HANDLE consola, int *columnas, int *filas){
    HWND ventana = GetConsoleWindow();
    CONSOLE_FONT_INFOEX fuente;
    CONSOLE_SCREEN_BUFFER_INFO info;
    RECT cliente;
    int intento, capacidadX, capacidadY;
    double escala = escalaVentana();

    GetConsoleScreenBufferInfo(consola, &info);
    *columnas = info.srWindow.Right - info.srWindow.Left + 1;
    *filas = info.srWindow.Bottom - info.srWindow.Top + 1;
    for(intento = 0; intento < 40; intento++){
        fuente.cbSize = sizeof(fuente);
        if(!GetClientRect(ventana, &cliente) || !GetCurrentConsoleFontEx(consola, FALSE, &fuente) ||
           fuente.dwFontSize.X <= 0 || fuente.dwFontSize.Y <= 0)
            break;
        // celdas que caben de verdad, con la letra al tamano que se ve en pantalla
        capacidadX = (int)((cliente.right - cliente.left) / (fuente.dwFontSize.X * escala));
        capacidadY = (int)((cliente.bottom - cliente.top) / (fuente.dwFontSize.Y * escala));
        if(capacidadX >= CONSOLA_ANCHO + 2 && capacidadY >= CONSOLA_ALTO + 2){
            *columnas = capacidadX;
            *filas = capacidadY;
            break;
        }
        if(fuente.dwFontSize.Y <= 8)
            break;
        fuente.dwFontSize.Y--;
        fuente.dwFontSize.X = 0;
        SetCurrentConsoleFontEx(consola, FALSE, &fuente);
        Sleep(20);
        if(GetConsoleScreenBufferInfo(consola, &info)){
            *columnas = info.srWindow.Right - info.srWindow.Left + 1;
            *filas = info.srWindow.Bottom - info.srWindow.Top + 1;
        }
    }
}

// Pone la ventana maximizada (completa = 0) o en pantalla completa
// (completa = 1). Si conservar es 1, vuelve a dibujar lo que habia en pantalla
void aplicarVista(int completa, int conservar){
    HANDLE consola = GetStdHandle(STD_OUTPUT_HANDLE);
    HWND ventana = GetConsoleWindow();
    MONITORINFO monitor = {0};
    CONSOLE_SCREEN_BUFFER_INFO info;
    CONSOLE_CURSOR_INFO cursor;
    CHAR_INFO contenido[CONSOLA_ANCHO * (CONSOLA_ALTO + 1)];
    COORD dimensiones = {CONSOLA_ANCHO, CONSOLA_ALTO + 1}, origen = {0, 0}, tamano;
    SMALL_RECT area, destino;
    LONG_PTR estilo;
    int guardado = 0, x = 0, y = 0, columnas, filas;
    DWORD escritos;
    WORD atributos = FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE;

    monitor.cbSize = sizeof(monitor);
    if(!GetMonitorInfo(MonitorFromWindow(ventana, MONITOR_DEFAULTTONEAREST), &monitor))
        return;

    // copia de lo que se ve para dibujarlo otra vez al terminar
    if(conservar && GetConsoleScreenBufferInfo(consola, &info)){
        area.Left = consolaOrigenX;
        area.Top = consolaOrigenY;
        area.Right = area.Left + CONSOLA_ANCHO - 1;
        area.Bottom = area.Top + CONSOLA_ALTO;
        guardado = ReadConsoleOutputW(consola, contenido, dimensiones, origen, &area);
        x = info.dwCursorPosition.X - consolaOrigenX;
        y = info.dwCursorPosition.Y - consolaOrigenY;
        atributos = info.wAttributes;
    }
    if(conservar && existeVistaGuardada){
        memcpy(contenido, vistaGuardada, sizeof(contenido));
        x = cursorGuardado.X;
        y = cursorGuardado.Y;
        atributos = atributosGuardados;
        guardado = 1;
    }

    GetConsoleCursorInfo(consola, &cursor);
    mostrarCursor(0);
    SetConsoleDisplayMode(consola, completa ? CONSOLE_FULLSCREEN_MODE : CONSOLE_WINDOWED_MODE, &tamano);
    ajustarFuente(consola, monitor.rcWork);

    if(!completa){
        estilo = GetWindowLongPtr(ventana, GWL_STYLE);
        SetWindowLongPtr(ventana, GWL_STYLE, (estilo & ~WS_POPUP) | WS_CAPTION | WS_SYSMENU);
        SetWindowPos(ventana, HWND_NOTOPMOST, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_FRAMECHANGED);
        ShowWindow(ventana, SW_MAXIMIZE);
    }
    bloquearVentana();
    esperarVentanaEstable(consola);

    // la consola queda del tamano de la ventana y el area de trabajo centrada
    medirVentana(consola, &columnas, &filas);
    {
        COORD visible;
        SMALL_RECT vista = {0, 0, 0, 0};

        visible.X = columnas;
        visible.Y = filas;
        // primero se achica la vista, luego se cambia el area de texto y al
        // final la vista ocupa toda el area
        SetConsoleCursorPosition(consola, origen);
        SetConsoleWindowInfo(consola, TRUE, &vista);
        SetConsoleScreenBufferSize(consola, visible);
        // la vista no puede ser mas grande de lo que Windows permite
        GetConsoleScreenBufferInfo(consola, &info);
        if(columnas > info.dwMaximumWindowSize.X)
            columnas = info.dwMaximumWindowSize.X;
        if(filas > info.dwMaximumWindowSize.Y)
            filas = info.dwMaximumWindowSize.Y;
        // se agranda el area un momento y se devuelve a su tamano: asi la
        // ventana recalcula su medida y no quedan barras de desplazamiento
        visible.X = columnas + 1;
        visible.Y = filas + 1;
        SetConsoleScreenBufferSize(consola, visible);
        visible.X = columnas;
        visible.Y = filas;
        SetConsoleScreenBufferSize(consola, visible);
        vista.Right = columnas - 1;
        vista.Bottom = filas - 1;
        SetConsoleWindowInfo(consola, TRUE, &vista);
    }
    GetConsoleScreenBufferInfo(consola, &info);
    if(columnas > info.srWindow.Right - info.srWindow.Left + 1)
        columnas = info.srWindow.Right - info.srWindow.Left + 1;
    if(filas > info.srWindow.Bottom - info.srWindow.Top + 1)
        filas = info.srWindow.Bottom - info.srWindow.Top + 1;
    consolaOrigenX = info.srWindow.Left;
    consolaOrigenY = info.srWindow.Top;
    if(columnas > CONSOLA_ANCHO)
        consolaOrigenX += (columnas - CONSOLA_ANCHO) / 2;
    if(filas > CONSOLA_ALTO + 1)
        consolaOrigenY += (filas - CONSOLA_ALTO - 1) / 2;
    areaVisibleAnterior = info.srWindow;
    FillConsoleOutputCharacterW(consola, L' ', info.dwSize.X * info.dwSize.Y, origen, &escritos);
    FillConsoleOutputAttribute(consola, atributos, info.dwSize.X * info.dwSize.Y, origen, &escritos);

    if(guardado){
        destino.Left = consolaOrigenX;
        destino.Top = consolaOrigenY;
        destino.Right = destino.Left + CONSOLA_ANCHO - 1;
        destino.Bottom = destino.Top + CONSOLA_ALTO;
        WriteConsoleOutputW(consola, contenido, dimensiones, origen, &destino);
        gotoxy(x, y);
    }
    SetConsoleTextAttribute(consola, atributos);
    SetConsoleCursorInfo(consola, &cursor);
    vistaCompleta = completa;
    vistaPreparada = 1;
    if(guardado)
        guardarVista();

    // si quedaron barras de desplazamiento (la ventana se midio mientras
    // las tenia) se acomoda una vez mas, ya sin ellas
    if(!repitiendoVista && (GetWindowLong(ventana, GWL_STYLE) & (WS_HSCROLL | WS_VSCROLL))){
        repitiendoVista = 1;
        aplicarVista(completa, 1);
        repitiendoVista = 0;
    }
}

// F11: cambia entre ventana maximizada y pantalla completa
void alternarPantalla(void){
    aplicarVista(!vistaCompleta, 1);
}

// Se revisa mientras se espera una tecla: si la ventana cambio de tamano
// (otro monitor, F11 de Windows) la vuelve a acomodar sin perder lo que se ve
void ajustarVentana(void){
    HWND ventana = GetConsoleWindow();
    CONSOLE_SCREEN_BUFFER_INFO info;
    DWORD modo = 0;
    int completa;

    if(!vistaPreparada)
        return;
    if(GetConsoleDisplayMode(&modo)){
        completa = (modo & CONSOLE_FULLSCREEN) != 0;
        if(completa != vistaCompleta){
            aplicarVista(completa, 1);
            return;
        }
    }
    if(GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &info) &&
       memcmp(&info.srWindow, &areaVisibleAnterior, sizeof(areaVisibleAnterior)) != 0){
        aplicarVista(vistaCompleta, 1);
        return;
    }
    if(!vistaCompleta && (IsIconic(ventana) || !IsZoomed(ventana)))
        ShowWindow(ventana, SW_MAXIMIZE);

    // si la ventana mostro barras de desplazamiento se acomoda otra vez; se
    // intenta pocas veces para no repetirlo sin fin
    if(GetWindowLong(ventana, GWL_STYLE) & (WS_HSCROLL | WS_VSCROLL)){
        if(intentosBarras < 3){
            intentosBarras++;
            aplicarVista(vistaCompleta, 1);
        }
    }else{
        intentosBarras = 0;
    }
}

// Prepara la consola: acentos (UTF-8), paleta de la marca, letra, titulo y tamano
void configurarConsola(void){
    HANDLE consola = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_FONT_INFOEX fuente = {0};
    DWORD modo;

    SetProcessDPIAware();
    fuente.cbSize = sizeof(fuente);
    fuente.dwFontSize.Y = 20;
    fuente.FontFamily = FF_MODERN;
    fuente.FontWeight = FW_NORMAL;
    wcscpy(fuente.FaceName, L"Consolas");
    SetCurrentConsoleFontEx(consola, FALSE, &fuente);
    SetConsoleTextAttribute(consola, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
    aplicarPaleta();
    SetConsoleOutputCP(65001);
    GetConsoleMode(consola, &modo);
    SetConsoleMode(consola, modo | 4);   // 4 = permite los colores \033[...m
    SetConsoleTitleW(L"SGA | Sistema de Gestión Académica");
    bloquearVentana();
    aplicarVista(0, 0);
}

#endif
