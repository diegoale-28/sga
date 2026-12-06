#ifndef PLAN_H
#define PLAN_H

// Plan de evaluacion de la materia elegida: agregar, editar y eliminar
// evaluaciones. Cada cambio se guarda en el momento. Las notas solo se
// pueden cargar cuando el plan suma 100 %

// Dice si ya hay otra evaluacion con ese nombre (sin contar "ignorar")
int nombreEvalRepetido(Carga *c, char *nombre, int ignorar){
    int i;
    for(i = 0; i < c->nEval; i++)
        if(i != ignorar && compararTexto(c->eval[i].nombre, nombre) == 0)
            return 1;
    return 0;
}

// Muestra la lista de evaluaciones para elegir una. Devuelve su posicion o -1
int elegirEvaluacion(int d, char *titulo){
    Carga *c = &BD.car[cargaActual];
    int i, cur = 0;
    char p[16];

    for(i = 0; i < c->nEval; i++){
        LIN[i][0] = '\0';
        agregarCol(LIN[i], c->eval[i].nombre, 36);
        sprintf(p, "%d%%", c->eval[i].pct);
        agregarCol(LIN[i], p, 8);
    }
    cabeceraDocente(d, titulo);
    return lista("EVALUACIÓN                            PORCENTAJE", c->nEval, &cur);
}

// Pide nombre y porcentaje de una evaluacion. "ignorar" es la evaluacion
// que se edita (-1 si es nueva) y "maximo" el porcentaje disponible
// Devuelve 0 si se cancela con Esc
int pedirEvaluacion(int d, char *titulo, Evaluacion *ev, int ignorar, int maximo){
    Carga *c = &BD.car[cargaActual];
    char nombre[BYTES(CAR_EVAL)], pct[12], texto[100];
    int v;

    strcpy(nombre, ev->nombre);
    if(ev->pct > 0)
        snprintf(pct, sizeof(pct), "%d", ev->pct);
    else
        pct[0] = '\0';

    cabeceraDocente(d, titulo);
    sprintf(texto, "Porcentaje disponible: %d%%", maximo);
    centrar(9, CIAN, texto);

    vistaCampo(11, "Nombre", nombre, CAR_EVAL, TXT_LIBRE);
    vistaCampo(13, "Porcentaje (%)", pct, 3, TXT_DIGITOS);
    while(1){
        if(!pedir(11, "Nombre:", nombre, CAR_EVAL, TXT_LIBRE))
            return 0;
        recortar(nombre);
        if(largoTexto(nombre) < 2)
            estado(ROJO, "Escriba el nombre de la evaluación (mínimo 2 caracteres).");
        else if(nombreEvalRepetido(c, nombre, ignorar))
            estado(ROJO, "Ya existe una evaluación con ese nombre.");
        else
            break;
    }
    estado(RESET, "");

    while(1){
        if(!pedir(13, "Porcentaje (%):", pct, 3, TXT_DIGITOS))
            return 0;
        v = atoi(pct);
        if(v >= 1 && v <= maximo)
            break;
        sprintf(texto, "El porcentaje debe estar entre 1 y %d.", maximo);
        estado(ROJO, texto);
    }
    estado(RESET, "");

    strcpy(ev->nombre, nombre);
    ev->pct = v;
    return 1;
}

// Muestra el plan como una tabla: cada evaluacion con su peso y el total
// Se sale con Esc
void consultarPlan(int d){
    Carga *c = &BD.car[cargaActual];
    char t[160];
    int i, fila, total = totalPlan(cargaActual);

    cabeceraDocente(d, "CONSULTAR PLAN");

    strcpy(t, "   ");
    agregarCol(t, "EVALUACIÓN", 30);
    strcat(t, "PESO");
    escribirEn(10, 20, CIAN, t);
    gotoxy(20, 11);
    printf("%s", GRIS);
    for(i = 0; i < 40; i++)
        printf("─");
    printf("%s", RESET);

    fila = 12;
    for(i = 0; i < c->nEval; i++){
        sprintf(t, "%d. ", i + 1);
        agregarCol(t, c->eval[i].nombre, 30);
        sprintf(t + strlen(t), "%3d%%", c->eval[i].pct);
        escribirEn(fila, 20, RESET, t);
        fila++;
    }
    if(c->nEval == 0){
        escribirEn(fila, 23, GRIS, "(sin evaluaciones)");
        fila++;
    }

    gotoxy(20, fila);
    printf("%s", GRIS);
    for(i = 0; i < 40; i++)
        printf("─");
    printf("%s", RESET);

    strcpy(t, "   ");
    agregarCol(t, "TOTAL", 30);
    sprintf(t + strlen(t), "%3d%%", total);
    if(total == 100){
        escribirEn(fila + 1, 20, VERDE, t);
        escribirEn(fila + 3, 23, VERDE, "Plan completo: ya puede cargar notas.");
    }else{
        escribirEn(fila + 1, 20, AMARILLO, t);
        sprintf(t, "Faltan %d%% para completar el plan.", 100 - total);
        escribirEn(fila + 3, 23, AMARILLO, t);
    }
    esperarEsc();
}

void agregarEvaluacion(int d){
    Carga *c = &BD.car[cargaActual];
    Evaluacion nueva;
    int total = totalPlan(cargaActual);

    if(c->nEval >= MAX_EVAL){
        mensajeError("Se alcanzó el máximo de 8 evaluaciones.");
        return;
    }
    if(total >= 100){
        mensajeError("El plan ya suma 100%.\nEdite o elimine una evaluación primero.");
        return;
    }

    nueva.nombre[0] = '\0';
    nueva.pct = 0;
    if(!pedirEvaluacion(d, "AGREGAR EVALUACIÓN", &nueva, -1, 100 - total))
        return;

    nueva.id = c->sigEval;
    c->sigEval++;
    c->eval[c->nEval] = nueva;
    c->nEval++;
    guardado();
}

void editarEvaluacion(int d){
    Carga *c = &BD.car[cargaActual];
    Evaluacion copia;
    int k, disponible;

    if(c->nEval == 0){
        mensajeError("No hay evaluaciones para editar.");
        return;
    }
    k = elegirEvaluacion(d, "EDITAR EVALUACIÓN");
    if(k < 0)
        return;

    copia = c->eval[k];
    disponible = 100 - totalPlan(cargaActual) + copia.pct;
    if(!pedirEvaluacion(d, "EDITAR EVALUACIÓN", &copia, k, disponible))
        return;

    c->eval[k] = copia;
    guardado();
}

void eliminarEvaluacion(int d){
    Carga *c = &BD.car[cargaActual];
    char *b[2] = {"Eliminar", "Cancelar"};
    char t[200];
    int k, j, notas = 0;

    if(c->nEval == 0){
        mensajeError("No hay evaluaciones para eliminar.");
        return;
    }
    k = elegirEvaluacion(d, "ELIMINAR EVALUACIÓN");
    if(k < 0)
        return;

    for(j = 0; j < BD.nNota; j++)
        if(BD.nota[j].carga == cargaActual && BD.nota[j].eval == c->eval[k].id)
            notas++;

    cabeceraDocente(d, "ELIMINAR EVALUACIÓN");
    sprintf(t, "%s (%d%%)\n\nSe eliminarán también sus %d nota(s).\nEsta acción no se puede deshacer.",
            c->eval[k].nombre, c->eval[k].pct, notas);
    centrarLineas(11, AMARILLO, t);
    if(botones(17, b, 2, 1) != 0)
        return;

    quitarNotasEvaluacion(cargaActual, c->eval[k].id);
    for(j = k; j < c->nEval - 1; j++)
        c->eval[j] = c->eval[j + 1];
    c->nEval--;
    guardado();
}

void menuPlan(int d){
    int sel = 0, r;
    char *op[5] = {"Agregar evaluación", "Consultar plan", "Editar evaluación", "Eliminar evaluación",
                   "Volver"};

    while(1){
        cabeceraDocente(d, "PLAN DE EVALUACIÓN");
        r = menuVertical(11, op, 5, &sel);
        if(r < 0 || r == 4)
            return;
        if(r == 0)
            agregarEvaluacion(d);
        else if(r == 1)
            consultarPlan(d);
        else if(r == 2)
            editarEvaluacion(d);
        else
            eliminarEvaluacion(d);
    }
}

#endif
