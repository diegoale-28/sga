#ifndef ICONO_H
#define ICONO_H

#define LADO_ICONO 20

// Version para consola del logo de recursos/SGA.ico
static const char iconoPixeles[LADO_ICONO][LADO_ICONO + 1] = {
    "....++++++++++++....",
    ".++++++++++++++++++.",
    ".++++++++++++++++++.",
    ".+++############+++.",
    "++##++++++++++++##++",
    "++#++++++++++++++#++",
    "oo#oooooo##oooooo#oo",
    "oo#oooo######oooo#oo",
    "oo#oo##########oo#oo",
    "oo#oooo######oooo#oo",
    "oo#oooooo##oooooo#oo",
    "oo#oooooooooooooo#oo",
    "oo#oooo######oooo#oo",
    "oo#ooooo####ooooo#oo",
    "oo##oooooooooooo##oo",
    "xx################xx",
    ".#######xxxx#######.",
    ".##################.",
    ".xxxxxxxxxxxxxxxxxx.",
    "....xxxxxxxxxxxx....",
};

// Traduce los tonos del logo a la paleta ANSI
static int colorPixel(char pixel){
    switch(pixel){
        case '#': return 15;
        case '+': return 6;
        case 'x': return 5;
        case 'o': return 4;
        default: return 0;
    }
}

// Dibuja el logo centrado con dos pixeles por celda
void dibujarIcono(int fila){
    int y, x, arriba, abajo;
    int col = (CONSOLA_ANCHO - LADO_ICONO) / 2;

    for(y = 0; y < LADO_ICONO; y += 2){
        gotoxy(col, fila + y / 2);
        for(x = 0; x < LADO_ICONO; x++){
            arriba = colorPixel(iconoPixeles[y][x]);
            abajo = colorPixel(iconoPixeles[y + 1][x]);
            if(arriba == abajo)
                printf("\033[%dm ", abajo < 8 ? 40 + abajo : 100 + abajo - 8);
            else
                printf("\033[%d;%dm▀", arriba < 8 ? 30 + arriba : 90 + arriba - 8,
                       abajo < 8 ? 40 + abajo : 100 + abajo - 8);
        }
        printf("%s", RESET);
    }
}

#endif
