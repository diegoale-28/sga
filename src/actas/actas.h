#ifndef ACTAS_H
#define ACTAS_H

// Actas academicas, consulta, notas de cada estudiante y exportacion a un archivo de texto

void fichaNotasEstudiante(int car, int est){
    Carga *c = &BD.car[car];
    char t[160], a[16], p[16];
    double fin;
    int e;

    pantalla("DETALLE DE NOTAS", descCargaLarga(car));
    campoInfo(9, "Cédula:", BD.est[est].cedula);
    campoInfo(10, "Alumno:", BD.est[est].nombre);

    // tabla con cada evaluacion, su peso y la nota del estudiante
    caja(12, 6, 68, 12, BORDE);
    escribirEn(13, 8, CIAN, "Evaluación                       Peso          Nota");
    bordeUI(14, 6, 68, "├", "┤", GRIS);
    for(e = 0; e < c->nEval; e++){
        int j = indiceNota(est, car, c->eval[e].id);

        sprintf(p, "%d%%", c->eval[e].pct);
        if(j >= 0)
            sprintf(a, "%.1f", BD.nota[j].valor);
        else
            strcpy(a, "Sin nota");
        t[0] = '\0';
        agregarCol(t, c->eval[e].nombre, 32);
        agregarCol(t, p, 13);
        agregarCol(t, a, 10);
        escribirEn(15 + e, 8, BLANCO, t);
    }

    if(c->nEval == 0)
        centrar(18, GRIS, "Sin plan de evaluación");
    else if(!calcularFinal(est, car, &fin))
        centrar(11, VERDE, "Nota final: pendiente");
    else{
        sprintf(t, "Nota final: %.1f", fin);
        centrar(11, VERDE, t);
    }

    esperarEsc();
}

// ---------- Exportacion ----------

// Letra sin acento para el nombre del archivo. "b" es el segundo byte
// de la letra en UTF-8 (el primero siempre es 195)
char letraSinAcento(unsigned char b){
    switch(b){
        case 161: return 'a';   case 129: return 'A';
        case 169: return 'e';   case 137: return 'E';
        case 173: return 'i';   case 141: return 'I';
        case 179: return 'o';   case 147: return 'O';
        case 186: case 188: return 'u';
        case 154: case 156: return 'U';
        case 177: return 'n';   case 145: return 'N';
    }
    return 'x';
}

// Nombre del archivo del acta
void nombreArchivoActa(int car, char *nombre){
    char materia[BYTES(CAR_MATERIA)], *m = BD.car[car].materia;
    int i, n = 0;

    for(i = 0; m[i] != '\0'; i++){
        if((unsigned char)m[i] == 195){
            i++;
            materia[n] = letraSinAcento(m[i]);
        }else{
            materia[n] = m[i];
        }
        n++;
    }
    materia[n] = '\0';

    sprintf(nombre, "%s\\acta %s %s.txt", CARPETA_DATOS, nomSec(BD.car[car].seccion), materia);
}

// Fecha de hoy como dd/mm/aaaa
void fechaTexto(char *texto){
    time_t ahora = time(NULL);
    struct tm *hoy = localtime(&ahora);
    sprintf(texto, "%02d/%02d/%d", hoy->tm_mday, hoy->tm_mon + 1, hoy->tm_year + 1900);
}

// Escribe el acta en un archivo de texto con columnas
int escribirActa(int car, char *ruta){
    FILE *f;
    Carga *c = &BD.car[car];
    char linea[700], t[80], fecha[16];      // linea: hasta 8 evaluaciones con acentos
    int ids[MAX_EST], n, i, e, j;

    f = fopen(ruta, "w");
    if(f == NULL)
        return 0;

    fechaTexto(fecha);
    fprintf(f, "ACTA ACADÉMICA\n==============\n\n");
    fprintf(f, "Materia : %s\n", c->materia);
    fprintf(f, "Docente : %s\n", docenteDeCarga(car));
    fprintf(f, "Trayecto: %d\n", BD.sec[c->seccion].trayecto);
    fprintf(f, "Sección : %c\n", BD.sec[c->seccion].letra);
    fprintf(f, "Fecha   : %s\n\n", fecha);

    linea[0] = '\0';
    agregarCol(linea, "CÉDULA", 10);
    agregarCol(linea, "ALUMNO", 40);
    for(e = 0; e < c->nEval; e++){
        sprintf(t, "%s (%d%%)", c->eval[e].nombre, c->eval[e].pct);
        agregarCol(linea, t, 20);
    }
    agregarCol(linea, "NOTA FINAL", 10);
    fprintf(f, "%s\n", linea);

    n = estudiantesDeSeccion(c->seccion, ids);
    for(i = 0; i < n; i++){
        linea[0] = '\0';
        agregarCol(linea, BD.est[ids[i]].cedula, 10);
        agregarCol(linea, BD.est[ids[i]].nombre, 40);
        for(e = 0; e < c->nEval; e++){
            j = indiceNota(ids[i], car, c->eval[e].id);
            if(j >= 0)
                sprintf(t, "%.1f", BD.nota[j].valor);
            else
                strcpy(t, "-");
            agregarCol(linea, t, 20);
        }
        textoFinal(ids[i], car, t);
        agregarCol(linea, t, 10);
        fprintf(f, "%s\n", linea);
    }

    if(fclose(f) != 0)
        return 0;
    return 1;
}

// Guarda el acta en la carpeta datos (si ya existia, se reemplaza)
void exportarActa(int car){
    char ruta[200], t[300];
    int exportada;

    nombreArchivoActa(car, ruta);
    pantallaCarga("Exportando acta...");
    exportada = escribirActa(car, ruta);
    finalizarCarga(ESPERA_CARGA);

    pantalla("EXPORTAR ACTA", descCargaLarga(car));
    if(!exportada){
        mensajeError("No se pudo crear el archivo.\nVerifique que no esté abierto en otro programa.");
        return;
    }
    sprintf(t, "Acta exportada correctamente:\n\n%s", ruta + strlen(CARPETA_DATOS) + 1);
    mensajeAviso(t);
}

// ---------- Consulta ----------

// Lista la nota final de cada estudiante
void mostrarActa(int car){
    int ids[MAX_EST], n, i, cur = 0, k;
    char t[200];

    while(1){
        n = estudiantesDeSeccion(BD.car[car].seccion, ids);
        for(i = 0; i < n; i++){
            char f[16];
            LIN[i][0] = 0;
            agregarCol(LIN[i], BD.est[ids[i]].cedula, 12);
            agregarCol(LIN[i], BD.est[ids[i]].nombre, 40);
            textoFinal(ids[i], car, f);
            agregarCol(LIN[i], f, 10);
        }

        pantalla("ACTA ACADÉMICA", descCargaLarga(car));
        sprintf(t, "Docente: %s", docenteDeCarga(car));
        centrar(8, GRIS, t);
        k = lista("CÉDULA       ALUMNO                                   NOTA FINAL", n, &cur);
        if(k < 0)
            return;
        fichaNotasEstudiante(car, ids[k]);
    }
}

// Lista las materias de una seccion
int elegirMateria(int sec, char *titulo){
    int ids[MAX_CAR], n, i, cur = 0, k;

    n = cargasDeSeccion(sec, ids);
    for(i = 0; i < n; i++){
        LIN[i][0] = 0;
        agregarCol(LIN[i], BD.car[ids[i]].materia, 32);
        agregarCol(LIN[i], docenteDeCarga(ids[i]), 40);
    }
    {
        char contexto[80];
        sprintf(contexto, "Seleccione la materia - Sección %s", nomSec(sec));
        pantalla(titulo, contexto);
    }
    k = lista("MATERIA                          DOCENTE", n, &cur);
    if(k < 0)
        return -1;
    return ids[k];
}

void consultarActaAdmin(void){
    int sec = elegirSeccion("CONSULTAR ACTA", -1, 1);
    int car;

    if(sec < 0)
        return;
    car = elegirMateria(sec, "CONSULTAR ACTA");
    if(car >= 0)
        mostrarActa(car);
}

void exportarActaAdmin(void){
    int sec = elegirSeccion("EXPORTAR ACTA", -1, 1);
    int car;

    if(sec < 0)
        return;
    car = elegirMateria(sec, "EXPORTAR ACTA");
    if(car >= 0)
        exportarActa(car);
}

void menuActas(void){
    int sel = 0;

    while(1){
        char *op[3] = {"Consultar acta", "Exportar acta", "Volver"};
        int r;

        pantalla("ACTAS Y REPORTES", NULL);
        r = menuVertical(10, op, 3, &sel);
        if(r < 0 || r == 2)
            return;
        if(r == 0)
            consultarActaAdmin();
        else
            exportarActaAdmin();
    }
}

#endif
