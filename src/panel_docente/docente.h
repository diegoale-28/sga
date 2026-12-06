#ifndef DOCENTE_H
#define DOCENTE_H

// Panel del docente: primero elige la materia con la que va a trabajar y
// despues entra a las demas opciones (plan, notas y acta de esa materia)

int cargaActual = -1;      // materia (carga) con la que trabaja el docente

// Titulo de la pantalla con el nombre del docente y la materia elegida
void cabeceraDocente(int d, char *seccion){
    char t[260];

    pantalla(seccion, "");
    sprintf(t, "Docente: %s", BD.doc[d].nombre);
    centrar(FILA_CONTEXTO, CIAN, t);
    if(cargaActual >= 0){
        sprintf(t, "Materia: %s", descCargaLarga(cargaActual));
        centrar(8, VERDE, t);
    }
}

// Lista las materias del docente. Devuelve 1 si eligio una y 0 si no
int seleccionarMateria(int d){
    int ids[MAX_CAR], n, i, cur = 0, k;

    n = cargasDeDocente(d, ids);
    if(n == 0){
        cabeceraDocente(d, "SELECCIONAR MATERIA");
        mensajeError("No tiene materias asignadas.\nSolicite al administrador que se las asigne.");
        return 0;
    }

    for(i = 0; i < n; i++){
        LIN[i][0] = '\0';
        agregarCol(LIN[i], BD.car[ids[i]].materia, 32);
        agregarCol(LIN[i], nomSec(BD.car[ids[i]].seccion), 10);
        if(ids[i] == cargaActual){
            agregarCol(LIN[i], "(actual)", 10);
            cur = i;
        }
    }

    cabeceraDocente(d, "SELECCIONAR MATERIA");
    k = lista("MATERIA                          SECCIÓN", n, &cur);
    if(k < 0)
        return 0;
    cargaActual = ids[k];
    return 1;
}

// ---------- Acta de la materia ----------

void menuActaDocente(int d){
    int sel = 0;

    while(1){
        char *op[3] = {"Consultar acta", "Exportar acta", "Volver"};
        int r;

        cabeceraDocente(d, "ACTA ACADÉMICA");
        r = menuVertical(11, op, 3, &sel);
        if(r < 0 || r == 2)
            return;
        if(r == 0)
            mostrarActa(cargaActual);
        else
            exportarActa(cargaActual);
    }
}

#endif
