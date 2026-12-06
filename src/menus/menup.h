#ifndef MENUP_H
#define MENUP_H

// Menu de sesion con acciones de cuenta al pie
static int menuPanelSesion(int fila, char *op[], int *sel){
    const PosicionOpcion posiciones[] = {
        {fila, 6, 32, 1, OPCION_NORMAL}, {fila, 42, 32, 1, OPCION_NORMAL},
        {fila + 4, 6, 32, 1, OPCION_NORMAL}, {fila + 4, 42, 32, 1, OPCION_NORMAL},
        {fila + 10, 6, 22, 1, OPCION_SECUNDARIA}, {fila + 10, 56, 18, 1, OPCION_NORMAL}
    };
    int opcion;

    bordeUI(fila + 8, 6, 68, "─", "─", BORDE);
    do{
        opcion = menuDistribuido(posiciones, op, 6, 2, sel);
    }while(opcion < 0);
    return opcion;
}

void menuAdministrador(void){
    char *op[] = {"Estudiantes", "Docentes", "Secciones", "Actas y reportes",
                  "Cambiar contraseña", "Cerrar sesión"};
    int sel = 0, r;

    while(1){

        pantalla(NULL, NULL);
        escribirTitulo("MENÚ ADMINISTRADOR", 6);
        r = menuPanelSesion(9, op, &sel);
        if(r == 5)
            return;

        switch(r){
            case 0: menuEstudiantes(); break;
            case 1: menuDocentes(); break;
            case 2: menuSecciones(); break;
            case 3: menuActas(); break;
            case 4: cambiarClave(&BD.adminClave); break;
        }
    }
}

// Panel docente y cambio de materia
void panelDocente(int d){
    char *op[] = {"Plan de evaluación", "Registrar notas", "Ver y exportar acta",
                  "Cambiar materia", "Cambiar contraseña", "Cerrar sesión"};
    int sel = 0, r;

    cargaActual = -1;
    seleccionarMateria(d);
    while(1){
        cabeceraDocente(d, "PANEL DOCENTE");
        if(cargaActual < 0)
            centrar(8, GRIS, "Materia sin seleccionar");
        r = menuPanelSesion(10, op, &sel);
        if(r == 5)
            break;
        if(r < 3 && cargaActual < 0 && !seleccionarMateria(d))
            continue;
        switch(r){
            case 0: menuPlan(d); break;
            case 1: registrarNotas(d); break;
            case 2: menuActaDocente(d); break;
            case 3: seleccionarMateria(d); break;
            case 4: cambiarClave(&BD.doc[d].clave); break;
        }
    }
    cargaActual = -1;
}

#endif
