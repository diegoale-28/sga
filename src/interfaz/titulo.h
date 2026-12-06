#ifndef TITULO_H
#define TITULO_H

// Letras SGA en una matriz de 3 x 4, sin placa de fondo
void marcaSGA(void){
    static const char *letras[] = {
        "11101110010",
        "10001000101",
        "01101010111",
        "11101110101"
    };
    int x, y;
    for(y = 0; y < 4; y += 2){
        gotoxy(3, 1 + y / 2);
        printf("%s", CIAN);
        for(x = 0; x < 11; x++){
            int arriba = letras[y][x] == '1', abajo = letras[y + 1][x] == '1';
            printf("%s", arriba ? (abajo ? "█" : "▀") : (abajo ? "▄" : " "));
        }
        printf("%s", RESET);
    }
}

void titulo(void){
    marcaSGA();
    gotoxy(16, 2);
    printf("%sSistema de Gestión Académica%s", NEGRITA BLANCO, RESET);
    actualizarReloj(1);
}

#endif
