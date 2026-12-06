#ifndef MENU_H
#define MENU_H

// Portada y acceso al sistema
int menuPrincipal(void){
    static int opcion = 0;
    const PosicionOpcion posiciones[] = {
        {17, 25, 30, 1, OPCION_NORMAL},
        {21, 33, 14, 1, OPCION_SECUNDARIA}
    };
    char *op[] = {"Iniciar sesión", "Salir"};

    pantalla(NULL, NULL);
    dibujarIcono(5);
    centrar(16, NEGRITA BLANCO, "Bienvenido");
    return menuDistribuido(posiciones, op, 2, 1, &opcion);
}

#endif
