#ifndef DOCENTES_H
#define DOCENTES_H

// Docentes y sus cargas academicas: registrar, consultar, editar y eliminar

// Pide clave y confirmacion. Devuelve 0 si se cancela
int pedirClaveNueva(int fila, char *etiqueta, char *clave){
    char confirma[BYTES(CAR_CLAVE)] = "";

    while(1){
        clave[0] = 0;
        confirma[0] = 0;
        vistaCampo(fila, etiqueta, clave, CAR_CLAVE, TXT_CLAVE);
        vistaCampo(fila + 2, "Confirmar contraseña", confirma, CAR_CLAVE, TXT_CLAVE);
        if(!pedirValidado(fila, etiqueta, clave, CAR_CLAVE, TXT_CLAVE, VAL_CLAVE, 0))
            return 0;
        if(!pedir(fila + 2, "Confirmar contraseña:", confirma, CAR_CLAVE, TXT_CLAVE))
            return 0;
        if(strcmp(clave, confirma) == 0){
            estado(RESET, "");
            return 1;
        }
        estado(ROJO, "Las contraseñas no coinciden. Intente de nuevo.");
    }
}

void datosDocente(int d, int fila){
    Docente *doc = &BD.doc[d];      // puntero al docente para no repetir BD.doc[d]
    char t[20];

    campoInfo(fila, "Cédula:", doc->cedula);
    campoInfo(fila + 1, "Nombre:", doc->nombre);
    if(doc->telefono[0] != '\0')
        campoInfo(fila + 2, "Teléfono:", doc->telefono);
    else
        campoInfo(fila + 2, "Teléfono:", "-");
    sprintf(t, "%d", contarCargasDocente(d));
    campoInfo(fila + 3, "Cargas:", t);
}

// Escribe hasta "max" cargas del docente desde la fila indicada
void listarCargasDocente(int d, int fila, int max){
    int ids[MAX_CAR], n = cargasDeDocente(d, ids), i;
    char t[200];

    for(i = 0; i < n && i < max; i++){
        sprintf(t, "%d. %s", i + 1, descCarga(ids[i]));
        escribirEn(fila + i, 16, RESET, t);
    }
    if(n > max){
        sprintf(t, "... y %d más", n - max);
        escribirEn(fila + max, 16, GRIS, t);
    }
    if(n == 0)
        escribirEn(fila, 16, GRIS, "(sin cargas académicas)");
}

// Lista de docentes. Devuelve el elegido o -1
int elegirDocente(char *titulo, int *cursor){
    int ids[MAX_DOC], n = BD.nDoc, i, k;
    char t[20];

    pantalla(titulo, NULL);
    if(n == 0){
        mensajeInfo("No hay docentes registrados.");
        return -1;
    }
    for(i = 0; i < n; i++)
        ids[i] = i;
    ordenar(ids, n, ORDEN_DOCENTES);
    for(i = 0; i < n; i++){
        Docente *doc = &BD.doc[ids[i]];
        LIN[i][0] = 0;
        agregarCol(LIN[i], doc->cedula, 12);
        agregarCol(LIN[i], doc->nombre, 40);
        sprintf(t, "%d", contarCargasDocente(ids[i]));
        agregarCol(LIN[i], t, 6);
    }
    k = lista("CÉDULA       NOMBRE                                   CARGAS", n, cursor);
    if(k < 0)
        return -1;
    return ids[k];
}

// ---------- Cargas academicas ----------

// Crea la carga. Devuelve su indice o -1 si no hay espacio
int crearCarga(int docente, char *materia, int seccion){
    if(BD.nCar >= MAX_CAR)
        return -1;

    BD.car[BD.nCar].docente = docente;
    strcpy(BD.car[BD.nCar].materia, materia);
    BD.car[BD.nCar].seccion = seccion;
    BD.car[BD.nCar].nEval = 0;
    BD.car[BD.nCar].sigEval = 1;
    BD.nCar++;
    return BD.nCar - 1;
}

// Pide materia y seccion y crea la carga del docente
void agregarCargaDocente(int d){
    char materia[BYTES(CAR_MATERIA)] = "";

    while(1){
        int sec, c;

        pantalla("AGREGAR CARGA", BD.doc[d].nombre);
        vistaCampo(10, "Materia", materia, CAR_MATERIA, TXT_LIBRE);
        vistaCampo(12, "Sección", "Seleccionar al continuar", 30, TXT_LIBRE);
        if(!pedirValidado(10, "Materia:", materia, CAR_MATERIA, TXT_LIBRE, VAL_MATERIA, 0))
            return;
        sec = elegirSeccion("AGREGAR CARGA", -1, 0);
        if(sec < 0)
            return;

        c = conflictoCarga(materia, sec, -1);
        if(c >= 0){
            char t[260];
            pantalla("AGREGAR CARGA", NULL);
            sprintf(t, "%s ya está asignada en %s\nal docente %s.", BD.car[c].materia,
                     nomSec(sec), docenteDeCarga(c));
            mensajeError(t);
            continue;
        }
        if(crearCarga(d, materia, sec) < 0){
            mensajeError("Se alcanzó el máximo de cargas académicas.");
            return;
        }
        guardado();
        return;
    }
}

// Lista las cargas del docente y devuelve la elegida (indice de carga) o -1
int elegirCargaDocente(int d, char *titulo){
    int ids[MAX_CAR], n, i, cur = 0, k;
    char t[40];

    n = cargasDeDocente(d, ids);
    if(n == 0){
        pantalla(titulo, BD.doc[d].nombre);
        mensajeInfo("Este docente no tiene cargas académicas.");
        return -1;
    }
    for(i = 0; i < n; i++){
        LIN[i][0] = 0;
        agregarCol(LIN[i], BD.car[ids[i]].materia, 32);
        agregarCol(LIN[i], nomSec(BD.car[ids[i]].seccion), 10);
        sprintf(t, "%d", contarNotasCarga(ids[i]));
        agregarCol(LIN[i], t, 8);
    }
    pantalla(titulo, BD.doc[d].nombre);
    k = lista("MATERIA                           SECCIÓN     NOTAS", n, &cur);
    if(k < 0)
        return -1;
    return ids[k];
}

void editarCargaDocente(int d){
    int c = elegirCargaDocente(d, "EDITAR CARGA");
    char materia[BYTES(CAR_MATERIA)];
    int seccion, notas;
    char *b[2] = {"Guardar cambios", "Cancelar"};

    if(c < 0)
        return;

    strcpy(materia, BD.car[c].materia);
    seccion = BD.car[c].seccion;
    notas = contarNotasCarga(c);

    while(1){
        int otra;

        pantalla("EDITAR CARGA", descCarga(c));
        if(!pedirValidado(10, "Materia:", materia, CAR_MATERIA, TXT_LIBRE, VAL_MATERIA, 0))
            return;

        if(notas > 0){
            centrarLineas(13, AMARILLO, "Esta carga ya tiene notas: la sección no puede cambiarse.");
        }else{
            char *op[2] = {"Cambiar sección", "Mantener sección"};
            int r = botones(14, op, 2, 1);
            if(r < 0)
                return;
            if(r == 0){
                otra = elegirSeccion("EDITAR CARGA", -1, 0);
                if(otra < 0)
                    continue;
                seccion = otra;
            }
        }

        if(conflictoCarga(materia, seccion, c) >= 0){
            pantalla("EDITAR CARGA", NULL);
            mensajeError("Esa materia ya está asignada en esa sección.");
            continue;
        }

        pantalla("EDITAR CARGA", NULL);
        {
            char t[200];
            sprintf(t, "%s\n\npasará a\n\n%s - %s", descCarga(c), materia, nomSec(seccion));
            centrarLineas(10, RESET, t);
        }
        if(botones(18, b, 2, 0) != 0)
            return;

        strcpy(BD.car[c].materia, materia);
        BD.car[c].seccion = seccion;
        guardado();
        return;
    }
}

void eliminarCargaDocente(int d){
    int c = elegirCargaDocente(d, "ELIMINAR CARGA");
    char *b[2] = {"Eliminar", "Cancelar"};
    char t[300];
    int notas;

    if(c < 0)
        return;
    notas = contarNotasCarga(c);

    pantalla("ELIMINAR CARGA", NULL);
    sprintf(t, "%s\nDocente: %s\n\nSe eliminarán la carga, su plan de evaluación\ny sus %d nota(s). Esta acción no se puede deshacer.",
             descCarga(c), BD.doc[d].nombre, notas);
    centrarLineas(10, RESET, t);
    if(botones(18, b, 2, 1) != 0)
        return;

    eliminarCarga(c);
    guardado();
}

void gestionarCargas(int d){
    int sel = 0;

    while(1){
        char *op[4] = {"Agregar carga", "Editar carga", "Eliminar carga", "Volver"};
        int r;

        pantalla("CARGAS DEL DOCENTE", BD.doc[d].nombre);
        listarCargasDocente(d, 9, 4);

        r = menuVertical(14, op, 4, &sel);
        if(r < 0 || r == 3)
            return;
        if(r == 0)
            agregarCargaDocente(d);
        else if(r == 1)
            editarCargaDocente(d);
        else
            eliminarCargaDocente(d);
    }
}

// ---------- Registrar ----------

// Pide los datos del docente y, al guardarlo, abre la gestion de sus cargas
void registrarDocente(void){
    char cedula[BYTES(CAR_CEDULA)] = "", nombre[BYTES(CAR_NOMBRE)] = "";
    char telefono[BYTES(CAR_TELEFONO)] = "", clave[BYTES(CAR_CLAVE)];
    char *b[3] = {"Guardar", "Corregir", "Cancelar"};

    pantalla("REGISTRAR DOCENTE", NULL);
    if(BD.nDoc >= MAX_DOC){
        mensajeError("Se alcanzó el máximo de docentes.");
        return;
    }

    while(1){
        int r, d;
        Docente *nuevo;

        pantalla("REGISTRAR DOCENTE", NULL);
        vistaCampo(9, "Cédula", cedula, CAR_CEDULA, TXT_DIGITOS);
        vistaCampo(11, "Nombre y apellido", nombre, CAR_NOMBRE, TXT_LIBRE);
        vistaCampo(13, "Teléfono (opcional)", telefono, CAR_TELEFONO, TXT_DIGITOS);
        vistaCampo(15, "Contraseña", "", CAR_CLAVE, TXT_CLAVE);
        vistaCampo(17, "Confirmar contraseña", "", CAR_CLAVE, TXT_CLAVE);
        if(!pedirValidado(9, "Cédula:", cedula, CAR_CEDULA, TXT_DIGITOS, VAL_CEDULA_DOC, -1))
            return;
        if(!pedirValidado(11, "Nombre y apellido:", nombre, CAR_NOMBRE, TXT_LIBRE, VAL_NOMBRE, -1))
            return;
        if(!pedirValidado(13, "Teléfono:", telefono, CAR_TELEFONO, TXT_DIGITOS, VAL_TELEFONO, 0))
            return;
        if(!pedirClaveNueva(15, "Contraseña:", clave))
            return;

        pantalla("CONFIRMAR REGISTRO", NULL);
        {
            char *etiquetas[] = {"Cédula", "Nombre", "Teléfono"};
            char *valores[] = {cedula, nombre, telefono[0] ? telefono : "-"};
            resumenDatos(etiquetas, valores, 3);
        }
        r = botones(18, b, 3, 0);
        if(r == 1)
            continue;
        if(r != 0)
            return;

        d = BD.nDoc;
        BD.nDoc++;
        nuevo = &BD.doc[d];
        strcpy(nuevo->cedula, cedula);
        strcpy(nuevo->nombre, nombre);
        strcpy(nuevo->telefono, telefono);
        nuevo->clave = cifrarClave(clave);
        if(!persistir())
            return;
        mensajeAviso("Guardado correctamente.\n\nAhora agregue sus cargas académicas.");
        gestionarCargas(d);
        return;
    }
}

// ---------- Consultar ----------

// Lista de docentes; Enter muestra sus datos y sus cargas hasta pulsar Esc
void consultarDocentes(void){
    int cur = 0, d;

    while((d = elegirDocente("CONSULTAR DOCENTES", &cur)) >= 0){
        pantalla("DOCENTE", NULL);
        datosDocente(d, 8);
        escribirEn(13, 14, CIAN, "CARGAS ACADÉMICAS");
        listarCargasDocente(d, 14, 5);
        esperarEsc();
    }
}

// ---------- Editar ----------

void editarDatosDocente(int d){
    Docente *doc = &BD.doc[d];
    char nombre[BYTES(CAR_NOMBRE)], cedula[BYTES(CAR_CEDULA)], telefono[BYTES(CAR_TELEFONO)];
    char *b[2] = {"Guardar cambios", "Cancelar"};

    strcpy(nombre, doc->nombre);
    strcpy(cedula, doc->cedula);
    strcpy(telefono, doc->telefono);

    pantalla("EDITAR DOCENTE", NULL);
    vistaCampo(10, "Cédula (ID)", cedula, CAR_CEDULA, TXT_DIGITOS);
    vistaCampo(12, "Nombre y apellido", nombre, CAR_NOMBRE, TXT_LIBRE);
    vistaCampo(14, "Teléfono (opcional)", telefono, CAR_TELEFONO, TXT_DIGITOS);
    if(!pedirValidado(12, "Nombre y apellido:", nombre, CAR_NOMBRE, TXT_LIBRE, VAL_NOMBRE, d))
        return;
    if(!pedirValidado(14, "Teléfono:", telefono, CAR_TELEFONO, TXT_DIGITOS, VAL_TELEFONO, 0))
        return;
    if(botones(18, b, 2, 0) != 0)
        return;

    strcpy(doc->nombre, nombre);
    strcpy(doc->telefono, telefono);
    guardado();
}

void cambiarClaveDeDocente(int d){
    char clave[BYTES(CAR_CLAVE)];

    pantalla("CAMBIAR CONTRASEÑA", BD.doc[d].nombre);
    if(!pedirClaveNueva(10, "Nueva contraseña:", clave))
        return;

    BD.doc[d].clave = cifrarClave(clave);
    guardado();
}

// Elige un docente y ofrece sus datos, sus cargas y su contrasena
void editarDocente(void){
    int cur = 0, d = elegirDocente("EDITAR DOCENTE", &cur), sel = 0;

    if(d < 0)
        return;
    while(1){
        char *op[4] = {"Editar datos", "Gestionar cargas", "Cambiar contraseña", "Volver"};
        int r;

        pantalla("EDITAR DOCENTE", NULL);
        datosDocente(d, 9);
        r = menuVertical(15, op, 4, &sel);
        if(r < 0 || r == 3)
            return;
        if(r == 0)
            editarDatosDocente(d);
        else if(r == 1)
            gestionarCargas(d);
        else
            cambiarClaveDeDocente(d);
    }
}

// ---------- Eliminar ----------

void borrarDocente(void){
    char *b[2] = {"Eliminar", "Cancelar"};
    char t[200];
    int cur = 0, d = elegirDocente("ELIMINAR DOCENTE", &cur), cargas, notas = 0, i;

    if(d < 0)
        return;
    cargas = contarCargasDocente(d);
    for(i = 0; i < BD.nCar; i++)
        if(BD.car[i].docente == d)
            notas += contarNotasCarga(i);

    pantalla("ELIMINAR DOCENTE", NULL);
    datosDocente(d, 9);
    if(cargas > 0)
        sprintf(t, "Se eliminarán también sus %d carga(s) y %d nota(s).\nEsta acción no se puede deshacer.",
                 cargas, notas);
    else
        sprintf(t, "Esta acción no se puede deshacer.");
    centrarLineas(15, AMARILLO, t);
    if(botones(19, b, 2, 1) != 0)
        return;

    eliminarDocente(d);
    guardado();
}

void menuDocentes(void){
    int sel = 0;

    while(1){
        char *op[5] = {"Registrar docente", "Consultar docentes", "Editar docente",
                             "Eliminar docente", "Volver"};
        int r;

        pantalla("DOCENTES", NULL);
        r = menuVertical(10, op, 5, &sel);
        if(r < 0 || r == 4)
            return;
        if(r == 0)
            registrarDocente();
        else if(r == 1)
            consultarDocentes();
        else if(r == 2)
            editarDocente();
        else
            borrarDocente();
    }
}

#endif
