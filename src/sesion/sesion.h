#ifndef SESION_H
#define SESION_H

#define SESION_CANCELADA 0
#define SESION_ADMIN 1
#define SESION_DOCENTE 2

#define MAX_INTENTOS 3

// Tiempo que se muestran las pantallas de carga al entrar y salir
#define ESPERA_SESION 1000

void cerrarSesion(void){
    pantallaCarga("Cerrando sesión...");
    finalizarCarga(ESPERA_SESION);
}

// Formulario de acceso: usuario, contrasena y el boton Ingresar. Se pasa de
// uno a otro con Enter, Tab o las flechas. Devuelve 0 si se pulsa Esc
int formularioAcceso(char *usuario, char *clave){
    int activo = 0, i, k;
    char *valores[2];
    char *etiquetas[] = {"Usuario o cédula", "Contraseña"};

    valores[0] = usuario;
    valores[1] = clave;
    pantalla(NULL, NULL);
    escribirTitulo("INICIAR SESIÓN", 18);
    escribirEn(23, 18, GRIS, "Esc  Volver");
    while(1){
        mostrarCursor(0);
        for(i = 0; i < 2; i++){
            escribirEn(9 + i * 4, 18, activo == i ? CIAN : BLANCO, etiquetas[i]);
            cajaCampo(11 + i * 4, 18, 44, activo == i ? CIAN : BORDE, valores[i], i == 1, 0, 0);
        }
        opcionUI(18, 20, 40, 1, "Ingresar", activo == 2, OPCION_NORMAL);
        if(activo < 2){
            gotoxy(20 + largoTexto(valores[activo]), 11 + activo * 4);
            mostrarCursor(1);
        }
        k = obtenerTecla();
        if(k == TECLA_ESC){ mostrarCursor(0); return 0; }
        if(k == TECLA_ARRIBA){ if(activo > 0) activo--; }
        else if(k == TECLA_ABAJO){ if(activo < 2) activo++; }
        else if(k == TECLA_TAB) activo = (activo + 1) % 3;
        else if(k == TECLA_ENTER){
            if(activo < 2) activo++;
            else {
                recortar(usuario);
                if(usuario[0] == 0 || clave[0] == 0){
                    estado(ROJO, "Complete el usuario y la contraseña.");
                    activo = usuario[0] == 0 ? 0 : 1;
                }else{ mostrarCursor(0); return 1; }
            }
        }else if(activo < 2){
            if(k == TECLA_BORRAR) borrarUltima(valores[activo]);
            else if(largoTexto(valores[activo]) < (activo == 0 ? CAR_USUARIO : CAR_CLAVE) &&
                    letraValida(k, activo == 0 ? TXT_LIBRE : TXT_CLAVE)){
                agregarLetra(valores[activo], k);
                estado(RESET, "");
            }
        }
    }
}

// Pide usuario o cedula y contrasena. Devuelve el tipo de sesion; para un
// docente deja su indice en *docente
int iniciarSesion(int *docente){
    int intentos = 0;

    while(intentos < MAX_INTENTOS){
        char usuario[BYTES(CAR_USUARIO)] = "", clave[BYTES(CAR_CLAVE)] = "";
        unsigned long hash;
        int d;

        if(!formularioAcceso(usuario, clave))
            return SESION_CANCELADA;
        recortar(usuario);
        pantallaCarga("Iniciando sesión...");
        hash = cifrarClave(clave);
        finalizarCarga(ESPERA_SESION);

        if(compararTexto(usuario, BD.adminUsuario) == 0 && hash == BD.adminClave)
            return SESION_ADMIN;

        d = buscarDocenteCedula(usuario);
        if(d >= 0 && BD.doc[d].clave == hash){
            *docente = d;
            return SESION_DOCENTE;
        }

        intentos++;
        if(intentos < MAX_INTENTOS){
            char t[100];
            sprintf(t, "Usuario o contraseña incorrectos.\n\nIntento %d de %d.", intentos, MAX_INTENTOS);
            mensajeError(t);
        }
    }

    pantalla("INICIAR SESIÓN", NULL);
    mensajeError("Usuario o contraseña incorrectos.\n\nDemasiados intentos fallidos.\nRegresando al menú principal.");
    return SESION_CANCELADA;
}

#endif
