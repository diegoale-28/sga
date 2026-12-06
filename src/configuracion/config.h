#ifndef CONFIG_H
#define CONFIG_H

// Pide la contrasena actual y una nueva
void cambiarClave(unsigned long *clave){
    char actual[BYTES(CAR_CLAVE)], nueva[BYTES(CAR_CLAVE)];
    char *b[2] = {"Guardar", "Cancelar"};

    pantalla("CAMBIAR CONTRASEÑA", NULL);
    vistaCampo(9, "Contraseña actual", "", CAR_CLAVE, TXT_CLAVE);
    vistaCampo(11, "Nueva contraseña", "", CAR_CLAVE, TXT_CLAVE);
    vistaCampo(13, "Confirmar contraseña", "", CAR_CLAVE, TXT_CLAVE);
    while(1){
        actual[0] = 0;
        if(!pedir(9, "Contraseña actual:", actual, CAR_CLAVE, TXT_CLAVE))
            return;
        if(cifrarClave(actual) == *clave){
            estado(RESET, "");
            break;
        }
        estado(ROJO, "La contraseña actual no es correcta.");
    }
    if(!pedirClaveNueva(11, "Nueva contraseña:", nueva))
        return;
    if(botones(18, b, 2, 0) != 0)
        return;

    *clave = cifrarClave(nueva);
    guardado();
}

#endif
