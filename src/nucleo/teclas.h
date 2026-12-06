#ifndef TECLAS_H
#define TECLAS_H

// Codigos de las teclas especiales que usa el sistema
#define TECLA_ENTER 13
#define TECLA_ESC 27
#define TECLA_BORRAR 8
#define TECLA_TAB 9
#define TECLA_ARRIBA 1001
#define TECLA_ABAJO 1002
#define TECLA_IZQUIERDA 1003
#define TECLA_DERECHA 1004
#define TECLA_REPAG 1005
#define TECLA_AVPAG 1006
#define TECLA_INICIO 1007
#define TECLA_FIN 1008

// Espera una tecla y la devuelve. Las flechas y otras teclas especiales
// llegan en dos partes (primero 0 o 224 y luego su codigo), por eso se
// leen dos veces y se cambian por las constantes TECLA_ARRIBA, TECLA_ABAJO, etc
// Se usa _getwch() para que tambien lleguen bien la ñ y las vocales con acento
// F11 cambia a pantalla completa y no se devuelve como tecla (devuelve 0)
int obtenerTecla(void){
    int tecla;

    guardarVista();
    fflush(stdout);              // que se vea todo lo escrito antes de esperar
    while(!_kbhit()){
        ajustarVentana();        // por si la ventana cambio de tamano
        actualizarReloj(0);
        Sleep(100);
    }
    tecla = _getwch();

    if(tecla == 0 || tecla == 224){
        tecla = _getwch();
        switch(tecla){
            case 133: alternarPantalla(); return 0;     // F11
            case 72: return TECLA_ARRIBA;
            case 80: return TECLA_ABAJO;
            case 75: return TECLA_IZQUIERDA;
            case 77: return TECLA_DERECHA;
            case 73: return TECLA_REPAG;
            case 81: return TECLA_AVPAG;
            case 71: return TECLA_INICIO;
            case 79: return TECLA_FIN;
            default: return 0;
        }
    }
    return tecla;
}

#endif
