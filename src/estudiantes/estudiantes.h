#ifndef ESTUDIANTES_H
#define ESTUDIANTES_H

// Estudiantes: registrar, consultar, editar y eliminar

void datosEstudiante(int id){
    Estudiante *e = &BD.est[id];
    char t[100];

    campoInfo(9, "Cédula:", e->cedula);
    campoInfo(10, "Nombre:", e->nombre);
    sprintf(t, "%d", BD.sec[e->seccion].trayecto);
    campoInfo(11, "Trayecto:", t);
    sprintf(t, "%c", BD.sec[e->seccion].letra);
    campoInfo(12, "Sección:", t);
    sprintf(t, "%d", contarNotasEstudiante(id));
    campoInfo(13, "Notas:", t);
}

// Lista de estudiantes. Devuelve el elegido o -1
int elegirEstudiante(char *titulo, int *cursor){
    int ids[MAX_EST], n = estudiantesDeSeccion(-1, ids), i, k;

    pantalla(titulo, NULL);
    if(n == 0){
        mensajeInfo("No hay estudiantes registrados.");
        return -1;
    }
    for(i = 0; i < n; i++){
        LIN[i][0] = 0;
        agregarCol(LIN[i], BD.est[ids[i]].cedula, 12);
        agregarCol(LIN[i], BD.est[ids[i]].nombre, 40);
        agregarCol(LIN[i], nomSec(BD.est[ids[i]].seccion), 8);
    }
    k = lista("CÉDULA       NOMBRE                                   SECCIÓN", n, cursor);
    if(k < 0)
        return -1;
    return ids[k];
}

// Formulario de registro con los tres datos en la misma pantalla. La seccion
// se cambia con las flechas izquierda y derecha. Devuelve 0 si se pulsa Esc
int formularioEstudiante(char *cedula, char *nombre, int *seccion){
    char *etiquetas[] = {"Cédula", "Nombre y apellido", "Sección"};
    char *valores[3], textoSeccion[120];
    int ids[MAX_SEC], cantidad = 0, indice = 0, activo = 0, i, k;
    char *error;
    for(i = 0; i < BD.nSec; i++) ids[cantidad++] = i;
    if(cantidad == 0) return 0;
    ordenar(ids, cantidad, ORDEN_SECCIONES);
    for(i = 0; i < cantidad; i++) if(ids[i] == *seccion) indice = i;
    pantalla("REGISTRAR ESTUDIANTE", NULL);
    while(1){
        sprintf(textoSeccion, "<  %s  >", nomSec(ids[indice]));
        valores[0] = cedula; valores[1] = nombre; valores[2] = textoSeccion;
        for(i = 0; i < 3; i++){
            escribirEn(9 + i * 4, 11, i == activo ? CIAN : BLANCO, etiquetas[i]);
            cajaCampo(11 + i * 4, 10, 60, i == activo ? CIAN : BORDE, valores[i], 0, 0, 0);
        }
        mostrarCursor(activo < 2);
        if(activo < 2)
            gotoxy(12 + largoTexto(valores[activo]), 11 + activo * 4);
        k = obtenerTecla();
        if(k == TECLA_ESC){ mostrarCursor(0); return 0; }
        if(k == TECLA_ARRIBA){
            if(activo > 0) activo--;
            estado(RESET, "");
        }else if(activo == 2 && (k == TECLA_IZQUIERDA || k == TECLA_DERECHA)){
            if(k == TECLA_IZQUIERDA && indice > 0) indice--;
            if(k == TECLA_DERECHA && indice < cantidad - 1) indice++;
        }else if(k == TECLA_ENTER || k == TECLA_TAB){
            if(activo < 2){
                recortar(valores[activo]);
                error = validarDato(activo == 0 ? VAL_CEDULA_EST : VAL_NOMBRE, valores[activo], -1);
                if(error != NULL){ estado(ROJO, error); continue; }
                estado(RESET, "");
                activo++;
            }else{
                // Al volver a un campo anterior no se omite su validacion
                error = validarDato(VAL_CEDULA_EST, cedula, -1);
                if(error != NULL){ activo = 0; estado(ROJO, error); continue; }
                error = validarDato(VAL_NOMBRE, nombre, -1);
                if(error != NULL){ activo = 1; estado(ROJO, error); continue; }
                *seccion = ids[indice];
                mostrarCursor(0);
                return 1;
            }
        }else if(activo < 2){
            if(k == TECLA_BORRAR) borrarUltima(valores[activo]);
            else if(largoTexto(valores[activo]) < (activo == 0 ? CAR_CEDULA : CAR_NOMBRE) &&
                    letraValida(k, activo == 0 ? TXT_DIGITOS : TXT_LIBRE))
                agregarLetra(valores[activo], k);
        }
    }
}

// ---------- Registrar ----------

void registrarEstudiante(void){
    char nombre[BYTES(CAR_NOMBRE)] = "", cedula[BYTES(CAR_CEDULA)] = "";
    int seccion = -1;

    pantalla("REGISTRAR ESTUDIANTE", NULL);
    if(BD.nEst >= MAX_EST){
        mensajeError("Se alcanzó el máximo de estudiantes.");
        return;
    }
    if(BD.nSec == 0){
        mensajeError("No hay secciones registradas.\nRegistre una sección primero.");
        return;
    }

    while(1){
        char *b[3] = {"Guardar", "Corregir", "Cancelar"};
        char t[100];
        int r;

        if(!formularioEstudiante(cedula, nombre, &seccion))
            return;

        pantalla("CONFIRMAR REGISTRO", NULL);
        sprintf(t, "Trayecto %d - %c", BD.sec[seccion].trayecto, BD.sec[seccion].letra);
        {
            char *etiquetas[] = {"Cédula", "Nombre", "Sección"};
            char *valores[] = {cedula, nombre, t};
            resumenDatos(etiquetas, valores, 3);
        }
        r = botones(18, b, 3, 0);
        if(r == 1)
            continue;
        if(r != 0)
            return;

        strcpy(BD.est[BD.nEst].nombre, nombre);
        strcpy(BD.est[BD.nEst].cedula, cedula);
        BD.est[BD.nEst].seccion = seccion;
        BD.nEst++;
        guardado();
        return;
    }
}

// ---------- Consultar ----------

void verEstudiante(int id){
    pantalla("ESTUDIANTE", NULL);
    datosEstudiante(id);
    esperarEsc();
}

void consultarEstudiantes(void){
    int cur = 0, id;

    while((id = elegirEstudiante("CONSULTAR ESTUDIANTES", &cur)) >= 0)
        verEstudiante(id);
}

// ---------- Editar ----------

// Cambia nombre, cedula y, si se pide, la seccion
void editarEstudiante(void){
    char *op[2] = {"Cambiar sección", "Mantener sección"};
    char *b[2] = {"Guardar cambios", "Cancelar"};
    char nombre[BYTES(CAR_NOMBRE)], cedula[BYTES(CAR_CEDULA)], t[200];
    int cur = 0, id = elegirEstudiante("EDITAR ESTUDIANTE", &cur), seccion, notas, r;
    Estudiante *e;

    if(id < 0)
        return;
    e = &BD.est[id];
    strcpy(nombre, e->nombre);
    strcpy(cedula, e->cedula);
    seccion = e->seccion;

    pantalla("EDITAR ESTUDIANTE", NULL);
    vistaCampo(10, "Cédula (ID)", cedula, CAR_CEDULA, TXT_DIGITOS);
    vistaCampo(12, "Nombre y apellido", nombre, CAR_NOMBRE, TXT_LIBRE);
    if(!pedirValidado(12, "Nombre y apellido:", nombre, CAR_NOMBRE, TXT_LIBRE, VAL_NOMBRE, id))
        return;
    sprintf(t, "Sección actual: %s", nomSec(seccion));
    centrar(14, CIAN, t);
    r = botones(16, op, 2, 1);
    if(r < 0)
        return;
    if(r == 0){
        seccion = elegirSeccion("EDITAR ESTUDIANTE", e->seccion, 0);
        if(seccion < 0)
            return;
    }

    pantalla("CONFIRMAR CAMBIOS", NULL);
    campoInfo(10, "Cédula:", cedula);
    campoInfo(11, "Nombre:", nombre);
    sprintf(t, "Trayecto %d - %c", BD.sec[seccion].trayecto, BD.sec[seccion].letra);
    campoInfo(12, "Sección:", t);
    notas = contarNotasEstudianteSeccion(id, e->seccion);
    if(seccion != e->seccion && notas > 0){
        sprintf(t, "Tiene %d nota(s) en %s: se conservan,\npero no pasan a la nueva sección.",
                 notas, nomSec(e->seccion));
        centrarLineas(14, AMARILLO, t);
    }
    if(botones(18, b, 2, 0) != 0)
        return;

    strcpy(e->nombre, nombre);
    e->seccion = seccion;
    guardado();
}

// ---------- Eliminar ----------

void borrarEstudiante(void){
    char *b[2] = {"Eliminar", "Cancelar"};
    char t[160];
    int cur = 0, id = elegirEstudiante("ELIMINAR ESTUDIANTE", &cur), notas;

    if(id < 0)
        return;
    notas = contarNotasEstudiante(id);

    pantalla("ELIMINAR ESTUDIANTE", NULL);
    datosEstudiante(id);
    if(notas > 0)
        sprintf(t, "Se eliminarán también sus %d nota(s).\nEsta acción no se puede deshacer.",
                 notas);
    else
        sprintf(t, "Esta acción no se puede deshacer.");
    centrarLineas(16, AMARILLO, t);
    if(botones(19, b, 2, 1) != 0)
        return;

    eliminarEstudiante(id);
    guardado();
}

void menuEstudiantes(void){
    int sel = 0;

    while(1){
        char *op[5] = {"Registrar estudiante", "Consultar estudiantes", "Editar estudiante",
                             "Eliminar estudiante", "Volver"};
        int r;

        pantalla("ESTUDIANTES", NULL);
        r = menuVertical(10, op, 5, &sel);
        if(r < 0 || r == 4)
            return;
        if(r == 0)
            registrarEstudiante();
        else if(r == 1)
            consultarEstudiantes();
        else if(r == 2)
            editarEstudiante();
        else
            borrarEstudiante();
    }
}

#endif
