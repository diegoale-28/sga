#ifndef CALIFICACIONES_H
#define CALIFICACIONES_H

// Registro, cambio y eliminacion de notas

// Pide una nota entre 0 y 20
int pedirNota(int d, int ev, int est, char *actual, double *valor){
    Carga *c = &BD.car[cargaActual];
    char t[200], buf[BYTES(5)] = "";

    if(strcmp(actual, "Sin nota") != 0)
        sprintf(buf, "%s", actual);

    cabeceraDocente(d, "REGISTRAR NOTA");
    sprintf(t, "%s (%d%%)", c->eval[ev].nombre, c->eval[ev].pct);
    campoInfo(10, "Evaluación:", t);
    campoInfo(11, "Alumno:", BD.est[est].nombre);
    campoInfo(12, "Nota actual:", actual);

    while(1){
        double v;

        if(!pedir(15, "Nueva nota (0-20):", buf, 5, TXT_DECIMAL))
            return 0;
        if(!leerDecimal(buf, &v) || v < 0 || v > 20){
            estado(ROJO, "La nota debe ser un número entre 0 y 20.");
            continue;
        }
        *valor = floor(v * 100 + 0.5) / 100;
        return 1;
    }
}

void registrarNotas(int d){
    Carga *c = &BD.car[cargaActual];
    int ev, ids[MAX_EST], n, i, cur = 0, k;
    char t[200], v[16];

    if(!planCompleto(cargaActual)){
        cabeceraDocente(d, "REGISTRAR NOTAS");
        mensajeError("Primero debe crear el plan de evaluación\n(los porcentajes deben sumar 100%).");
        return;
    }
    if(estudiantesDeSeccion(c->seccion, ids) == 0){
        cabeceraDocente(d, "REGISTRAR NOTAS");
        mensajeError("No hay estudiantes en esta sección.");
        return;
    }

    {
        int cursorEval = 0;
        for(i = 0; i < c->nEval; i++){
            LIN[i][0] = 0;
            sprintf(t, "%d. ", i + 1);
            agregarCol(LIN[i], t, 4);
            agregarCol(LIN[i], c->eval[i].nombre, 32);
            sprintf(t, "%d%%", c->eval[i].pct);
            agregarCol(LIN[i], t, 6);
        }
        cabeceraDocente(d, "SELECCIONE EVALUACIÓN");
        ev = lista("    EVALUACIÓN                         PESO", c->nEval, &cursorEval);
        if(ev < 0)
            return;
    }

    while(1){
        int nota;

        n = estudiantesDeSeccion(c->seccion, ids);
        for(i = 0; i < n; i++){
            int j = indiceNota(ids[i], cargaActual, c->eval[ev].id);
            LIN[i][0] = 0;
            sprintf(t, "%d.", i + 1);
            agregarCol(LIN[i], t, 4);
            agregarCol(LIN[i], BD.est[ids[i]].nombre, 40);
            if(j >= 0)
                sprintf(v, "%.1f", BD.nota[j].valor);
            else
                sprintf(v, "Sin nota");
            agregarCol(LIN[i], v, 10);
        }

        sprintf(t, "%s (%d%%)", c->eval[ev].nombre, c->eval[ev].pct);
        cabeceraDocente(d, t);
        k = lista("No.  ALUMNO                                   NOTA", n, &cur);
        if(k < 0)
            return;

        nota = indiceNota(ids[k], cargaActual, c->eval[ev].id);
        if(nota >= 0){
            char *op[3] = {"Cambiar nota", "Eliminar nota", "Volver"};
            int sel = 0, r;

            cabeceraDocente(d, "ACTUALIZAR NOTA");
            campoInfo(10, "Alumno:", BD.est[ids[k]].nombre);
            sprintf(t, "%.1f", BD.nota[nota].valor);
            campoInfo(11, "Nota actual:", t);
            r = menuVertical(14, op, 3, &sel);
            if(r == 1){
                cabeceraDocente(d, "ELIMINAR NOTA");
                campoInfo(10, "Alumno:", BD.est[ids[k]].nombre);
                campoInfo(11, "Nota actual:", t);
                centrar(14, AMARILLO, "¿Desea eliminar esta nota?");
                if(confirmar(17, "Sí", "No")){
                    quitarNota(ids[k], cargaActual, c->eval[ev].id);
                    if(persistir())
                        mensajeAviso("Nota eliminada correctamente.");
                }
                continue;
            }
            if(r != 0)
                continue;
            strcpy(v, t);
        }else{
            strcpy(v, "Sin nota");
        }

        {
            double valor;
            if(!pedirNota(d, ev, ids[k], v, &valor))
                continue;
            if(!ponerNota(ids[k], cargaActual, c->eval[ev].id, valor)){
                mensajeError("Se alcanzó el máximo de notas del sistema.");
                continue;
            }
            if(persistir())
                mensajeAviso("Nota guardada correctamente.");
            if(k < n - 1)
                cur = k + 1;
        }
    }
}

#endif
