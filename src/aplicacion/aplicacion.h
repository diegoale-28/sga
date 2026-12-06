#ifndef APLICACION_H
#define APLICACION_H

// Prepara la consola, carga los datos y muestra el menu principal hasta que
// el usuario elija Salir
void ejecutarAplicacion(void){
    int estadoDatos, opcion, docente;

    configurarConsola();
    mkdir(CARPETA_DATOS);            // si la carpeta ya existe

    pantallaCarga("Cargando los datos académicos...");
    estadoDatos = cargarDatos();
    finalizarCarga(ESPERA_CARGA);
    if(estadoDatos == -1){
        pantalla("ERROR", NULL);
        mensajeError("El archivo de datos está dañado o es incompatible.\nNo se modificó.");
        return;
    }
    if(estadoDatos == 1)            // se crea el archivo
        guardarDatos();

    while(1){
        opcion = menuPrincipal();
        if(opcion == -1 || opcion == 1)
            break;

        docente = -1;
        switch(iniciarSesion(&docente)){
            case SESION_ADMIN:
                menuAdministrador();
                cerrarSesion();
                break;
            case SESION_DOCENTE:
                panelDocente(docente);
                cerrarSesion();
                break;
        }
    }

    limpiarPantalla();
    mostrarCursor(1);
    restaurarPaleta();
}

#endif
