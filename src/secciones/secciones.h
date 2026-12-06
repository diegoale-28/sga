#ifndef SECCIONES_H
#define SECCIONES_H

// Secciones: registrar, consultar, editar y eliminar

void verEstudiante(int id);

// Lista de secciones por trayecto y letra. Devuelve la elegida o -1
// "excluir": seccion que no se ofrece. "requiereCargas": solo secciones con materias
int elegirSeccion(char *titulo, int excluir, int requiereCargas){
    int ids[MAX_SEC], n = 0, i, cur = 0, k;
    char t[40];

    for(i = 0; i < BD.nSec; i++)
        if(i != excluir && (!requiereCargas || contarCargasSeccion(i) > 0))
            ids[n++] = i;

    pantalla(titulo, NULL);
    if(n == 0){
        if(requiereCargas)
            mensajeError("No hay secciones con materias asignadas.");
        else if(excluir >= 0)
            mensajeError("No hay otra sección disponible.");
        else
            mensajeError("No hay secciones registradas.\nRegistre una sección primero.");
        return -1;
    }
    ordenar(ids, n, ORDEN_SECCIONES);
    for(i = 0; i < n; i++){
        Seccion *s = &BD.sec[ids[i]];
        LIN[i][0] = 0;
        sprintf(t, "Trayecto %d", s->trayecto);
        agregarCol(LIN[i], t, 12);
        sprintf(t, "Sección %c", s->letra);
        agregarCol(LIN[i], t, 12);
        sprintf(t, "%d", contarEstudiantesSeccion(ids[i]));
        agregarCol(LIN[i], t, 12);
        sprintf(t, "%d", contarCargasSeccion(ids[i]));
        agregarCol(LIN[i], t, 8);
    }
    k = lista("TRAYECTO     SECCIÓN      ESTUDIANTES  MATERIAS", n, &cur);
    if(k < 0)
        return -1;
    return ids[k];
}

// Pide trayecto y letra. Devuelve 1 si se completo, 0 si se cancela
int pedirDatosSeccion(char *titulo, int *trayecto, char *letra, int idPropio){
    char tr[BYTES(1)] = "", le[BYTES(1)] = "";

    if(*trayecto){
        sprintf(tr, "%d", *trayecto);
        sprintf(le, "%c", *letra);
    }

    while(1){
        int t, i;
        char c;

        pantalla(titulo, NULL);
        vistaCampo(10, "Trayecto (1-4)", tr, 1, TXT_DIGITOS);
        vistaCampo(12, "Sección (A-Z)", le, 1, TXT_LIBRE);
        while(1){
            if(!pedir(10, "Trayecto (1-4):", tr, 1, TXT_DIGITOS))
                return 0;
            if(tr[0] >= '1' && tr[0] <= '4'){
                estado(RESET, "");
                break;
            }
            estado(ROJO, "El trayecto debe ser un número del 1 al 4.");
        }
        while(1){
            if(!pedir(12, "Sección (A-Z):", le, 1, TXT_LIBRE))
                return 0;
            c = (char)toupper((unsigned char)le[0]);
            if(c >= 'A' && c <= 'Z'){
                estado(RESET, "");
                break;
            }
            estado(ROJO, "La sección debe ser una letra de la A a la Z.");
        }

        t = tr[0] - '0';
        i = buscarSeccion(t, c);
        if(i >= 0 && i != idPropio){
            mensajeError("Esa sección ya existe.");
            continue;
        }

        *trayecto = t;
        *letra = c;
        return 1;
    }
}

// ---------- Registrar ----------

void registrarSeccion(void){
    int trayecto = 0;
    char letra = 'A';
    char *b[2] = {"Guardar", "Cancelar"};
    char t[40];

    if(BD.nSec >= MAX_SEC){
        pantalla("REGISTRAR SECCIÓN", NULL);
        mensajeError("Se alcanzó el máximo de secciones.");
        return;
    }
    if(!pedirDatosSeccion("REGISTRAR SECCIÓN", &trayecto, &letra, -1))
        return;

    pantalla("REGISTRAR SECCIÓN", NULL);
    sprintf(t, "Trayecto %d - Sección %c", trayecto, letra);
    centrar(11, RESET, t);
    if(botones(14, b, 2, 0) != 0)
        return;

    BD.sec[BD.nSec].trayecto = trayecto;
    BD.sec[BD.nSec].letra = letra;
    BD.nSec++;
    guardado();
}

// ---------- Consultar ----------

void verEstudiantesSeccion(int id){
    int ids[MAX_EST], n, i, cur = 0, k;
    char contexto[40];

    while(1){
        n = estudiantesDeSeccion(id, ids);
        for(i = 0; i < n; i++){
            LIN[i][0] = 0;
            agregarCol(LIN[i], BD.est[ids[i]].cedula, 12);
            agregarCol(LIN[i], BD.est[ids[i]].nombre, 40);
        }
        sprintf(contexto, "Estudiantes de la sección %s", nomSec(id));
        pantalla("SECCIÓN", contexto);
        k = lista("CÉDULA       NOMBRE", n, &cur);
        if(k < 0)
            return;
        verEstudiante(ids[k]);
    }
}

void verMateriasSeccion(int id){
    int ids[MAX_CAR], n, i, cur = 0;
    char contexto[40];

    n = cargasDeSeccion(id, ids);
    for(i = 0; i < n; i++){
        LIN[i][0] = 0;
        agregarCol(LIN[i], BD.car[ids[i]].materia, 32);
        agregarCol(LIN[i], docenteDeCarga(ids[i]), 40);
    }
    sprintf(contexto, "Materias de la sección %s", nomSec(id));
    pantalla("SECCIÓN", contexto);
    while(lista("MATERIA                           DOCENTE", n, &cur) >= 0)
        ;
}

void consultarSecciones(void){
    int id;

    while((id = elegirSeccion("CONSULTAR SECCIONES", -1, 0)) >= 0){
        char *op[3] = {"Ver estudiantes", "Ver materias y docentes", "Volver"};
        int sel = 0, r;

        while(1){
            pantalla("SECCIÓN", nomSec(id));
            r = menuVertical(10, op, 3, &sel);
            if(r < 0 || r == 2)
                break;
            if(r == 0)
                verEstudiantesSeccion(id);
            else
                verMateriasSeccion(id);
        }
    }
}

// ---------- Editar ----------

void editarSeccion(void){
    char *b[2] = {"Guardar cambios", "Cancelar"};
    int id = elegirSeccion("EDITAR SECCIÓN", -1, 0), trayecto;
    char letra, t[80];

    if(id < 0)
        return;
    trayecto = BD.sec[id].trayecto;
    letra = BD.sec[id].letra;
    if(!pedirDatosSeccion("EDITAR SECCIÓN", &trayecto, &letra, id))
        return;

    pantalla("EDITAR SECCIÓN", NULL);
    sprintf(t, "%s  pasará a  Trayecto %d - Sección %c", nomSec(id), trayecto, letra);
    centrar(11, RESET, t);
    if(botones(14, b, 2, 0) != 0)
        return;

    BD.sec[id].trayecto = trayecto;
    BD.sec[id].letra = letra;
    guardado();
}

// ---------- Eliminar ----------

// Solo se elimina una seccion vacia, para no dejar estudiantes ni cargas sin seccion
void borrarSeccion(void){
    char *b[2] = {"Eliminar", "Cancelar"};
    int id = elegirSeccion("ELIMINAR SECCIÓN", -1, 0), alumnos, materias;
    char t[200];

    if(id < 0)
        return;
    alumnos = contarEstudiantesSeccion(id);
    materias = contarCargasSeccion(id);

    pantalla("ELIMINAR SECCIÓN", nomSec(id));
    if(alumnos > 0 || materias > 0){
        sprintf(t, "La sección tiene %d estudiante(s) y %d materia(s).\n\n"
                 "Cámbielos de sección o elimínelos antes de eliminarla.",
                 alumnos, materias);
        mensajeError(t);
        return;
    }
    sprintf(t, "Trayecto %d - Sección %c", BD.sec[id].trayecto, BD.sec[id].letra);
    centrar(11, RESET, t);
    centrar(13, AMARILLO, "Esta acción no se puede deshacer.");
    if(botones(16, b, 2, 1) != 0)
        return;

    eliminarSeccion(id);
    guardado();
}

void menuSecciones(void){
    int sel = 0;

    while(1){
        char *op[5] = {"Registrar sección", "Consultar secciones", "Editar sección",
                             "Eliminar sección", "Volver"};
        int r;

        pantalla("SECCIONES", NULL);
        r = menuVertical(10, op, 5, &sel);
        if(r < 0 || r == 4)
            return;
        if(r == 0)
            registrarSeccion();
        else if(r == 1)
            consultarSecciones();
        else if(r == 2)
            editarSeccion();
        else
            borrarSeccion();
    }
}

#endif
