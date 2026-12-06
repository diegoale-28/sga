#ifndef DATOS_H
#define DATOS_H

// Datos del sistema: registros, archivo de texto,etc

// Todo lo que guarda el programa
#define CARPETA_DATOS "datos"
#define ARCHIVO_DATOS "datos\\sistema.txt"
#define FIRMA_DATOS "SGA-TXT 1"

// Capacidad maxima de cada arreglo
#define MAX_EST 1000
#define MAX_DOC 200
#define MAX_SEC 104
#define MAX_CAR 800
#define MAX_NOTAS 30000
#define MAX_EVAL 8

// Letras maximas de cada texto
#define CAR_NOMBRE 40
#define CAR_CEDULA 9
#define CAR_TELEFONO 15
#define CAR_MATERIA 30
#define CAR_EVAL 20
#define CAR_CLAVE 20
#define CAR_USUARIO 20

// Bytes para guardar un texto
#define BYTES(c) ((c) * 2 + 1)

// Tipos de orden para la funcion ordenar()
#define ORDEN_ESTUDIANTES 1
#define ORDEN_DOCENTES 2
#define ORDEN_SECCIONES 3
#define ORDEN_CARGAS 4

typedef struct{
    char cedula[CAR_CEDULA + 1];
    char nombre[BYTES(CAR_NOMBRE)];
    int seccion;                    // posicion de su seccion
} Estudiante;

typedef struct{
    char cedula[CAR_CEDULA + 1];
    char nombre[BYTES(CAR_NOMBRE)];
    char telefono[CAR_TELEFONO + 1];
    unsigned long clave;            // la contrasena cifrada con cifrarClave()
} Docente;

typedef struct{
    int trayecto;                   // 1 a 4
    char letra;                     // A a Z
} Seccion;

typedef struct{
    int id;
    char nombre[BYTES(CAR_EVAL)];
    int pct;                        // porcentaje dentro del plan
} Evaluacion;

typedef struct{
    int docente;                    // posicion del docente
    char materia[BYTES(CAR_MATERIA)];
    int seccion;                    // posicion de la seccion
    int nEval;
    int sigEval;                    // id que tendra la proxima evaluacion
    Evaluacion eval[MAX_EVAL];      // plan de evaluacion
} Carga;

typedef struct{
    int est;
    int carga;
    int eval;                       // id de la evaluacion dentro de la carga
    double valor;
} Nota;

typedef struct{
    char adminUsuario[CAR_USUARIO + 1];
    unsigned long adminClave;
    int nEst, nDoc, nSec, nCar, nNota;
    Estudiante est[MAX_EST];
    Docente doc[MAX_DOC];
    Seccion sec[MAX_SEC];
    Carga car[MAX_CAR];
    Nota nota[MAX_NOTAS];
} Base;

Base BD;

// ---------- Contrasenas ----------

// Convierte la contrasena en un numero
unsigned long cifrarClave(char *clave){
    unsigned long h = 5381;
    int i;
    for(i = 0; clave[i] != '\0'; i++)
        h = h * 33 + (unsigned char)clave[i];
    return h;
}

// Deja la base vacia, con el administrador admin / admin
void iniciarBase(void){
    BD.nEst = 0;
    BD.nDoc = 0;
    BD.nSec = 0;
    BD.nCar = 0;
    BD.nNota = 0;
    strcpy(BD.adminUsuario, "admin");
    BD.adminClave = cifrarClave("admin");
}



// Escribe todos los datos en el archivo
int guardarDatos(void){
    FILE *f;
    int i, e;

    f = fopen(ARCHIVO_DATOS, "w");
    if(f == NULL)
        return 0;

    fprintf(f, "%s\n", FIRMA_DATOS);
    fprintf(f, "ADMIN|%s|%lu\n", BD.adminUsuario, BD.adminClave);
    for(i = 0; i < BD.nSec; i++)
        fprintf(f, "SECCION|%d|%c\n", BD.sec[i].trayecto, BD.sec[i].letra);
    for(i = 0; i < BD.nEst; i++)
        fprintf(f, "ESTUDIANTE|%s|%s|%d\n", BD.est[i].cedula, BD.est[i].nombre, BD.est[i].seccion);
    for(i = 0; i < BD.nDoc; i++)
        fprintf(f, "DOCENTE|%s|%s|%lu|%s\n", BD.doc[i].cedula, BD.doc[i].nombre, BD.doc[i].clave,
                BD.doc[i].telefono);
    for(i = 0; i < BD.nCar; i++){
        fprintf(f, "CARGA|%d|%s|%d|%d\n", BD.car[i].docente, BD.car[i].materia, BD.car[i].seccion,
                BD.car[i].sigEval);
        for(e = 0; e < BD.car[i].nEval; e++)
            fprintf(f, "EVALUACION|%d|%s|%d\n", BD.car[i].eval[e].id, BD.car[i].eval[e].nombre,
                    BD.car[i].eval[e].pct);
    }
    for(i = 0; i < BD.nNota; i++)
        fprintf(f, "NOTA|%d|%d|%d|%.2f\n", BD.nota[i].est, BD.nota[i].carga, BD.nota[i].eval,
                BD.nota[i].valor);

    if(fclose(f) != 0)
        return 0;
    return 1;
}

// Lee una linea del archivo y la agrega a la base
int leerLinea(char *linea, int *carga){
    int n;

    if(strncmp(linea, "ADMIN|", 6) == 0){
        n = sscanf(linea, "ADMIN|%20[^|]|%lu", BD.adminUsuario, &BD.adminClave);
        return n == 2;
    }
    if(strncmp(linea, "SECCION|", 8) == 0){
        Seccion s;
        n = sscanf(linea, "SECCION|%d|%c", &s.trayecto, &s.letra);
        if(n != 2 || BD.nSec >= MAX_SEC || s.trayecto < 1 || s.trayecto > 4 || s.letra < 'A' || s.letra > 'Z')
            return 0;
        BD.sec[BD.nSec] = s;
        BD.nSec++;
        return 1;
    }
    if(strncmp(linea, "ESTUDIANTE|", 11) == 0){
        Estudiante e;
        n = sscanf(linea, "ESTUDIANTE|%9[^|]|%80[^|]|%d", e.cedula, e.nombre, &e.seccion);
        if(n != 3 || BD.nEst >= MAX_EST)
            return 0;
        BD.est[BD.nEst] = e;
        BD.nEst++;
        return 1;
    }
    if(strncmp(linea, "DOCENTE|", 8) == 0){
        Docente d;
        strcpy(d.telefono, "");
        n = sscanf(linea, "DOCENTE|%9[^|]|%80[^|]|%lu|%15[^|\n]", d.cedula, d.nombre, &d.clave, d.telefono);
        if(n < 3 || BD.nDoc >= MAX_DOC)          // el telefono puede faltar
            return 0;
        BD.doc[BD.nDoc] = d;
        BD.nDoc++;
        return 1;
    }
    if(strncmp(linea, "CARGA|", 6) == 0){
        Carga c;
        n = sscanf(linea, "CARGA|%d|%60[^|]|%d|%d", &c.docente, c.materia, &c.seccion, &c.sigEval);
        if(n != 4 || BD.nCar >= MAX_CAR)
            return 0;
        c.nEval = 0;
        BD.car[BD.nCar] = c;
        *carga = BD.nCar;
        BD.nCar++;
        return 1;
    }
    if(strncmp(linea, "EVALUACION|", 11) == 0){
        Evaluacion ev;
        n = sscanf(linea, "EVALUACION|%d|%40[^|]|%d", &ev.id, ev.nombre, &ev.pct);
        if(n != 3 || *carga < 0 || BD.car[*carga].nEval >= MAX_EVAL || ev.pct < 1 || ev.pct > 100)
            return 0;
        BD.car[*carga].eval[BD.car[*carga].nEval] = ev;
        BD.car[*carga].nEval++;
        return 1;
    }
    if(strncmp(linea, "NOTA|", 5) == 0){
        Nota t;
        n = sscanf(linea, "NOTA|%d|%d|%d|%lf", &t.est, &t.carga, &t.eval, &t.valor);
        if(n != 4 || BD.nNota >= MAX_NOTAS || t.valor < 0 || t.valor > 20)
            return 0;
        BD.nota[BD.nNota] = t;
        BD.nNota++;
        return 1;
    }
    return 0;
}

// Dice si la carga tiene una evaluacion con ese id
int existeEvaluacion(int car, int id){
    int e;
    for(e = 0; e < BD.car[car].nEval; e++)
        if(BD.car[car].eval[e].id == id)
            return 1;
    return 0;
}

// Revisa que cada registro apunte a otro que exista
int referenciasValidas(void){
    int i;

    for(i = 0; i < BD.nEst; i++)
        if(BD.est[i].seccion < 0 || BD.est[i].seccion >= BD.nSec)
            return 0;
    for(i = 0; i < BD.nCar; i++)
        if(BD.car[i].docente < 0 || BD.car[i].docente >= BD.nDoc ||
           BD.car[i].seccion < 0 || BD.car[i].seccion >= BD.nSec)
            return 0;
    for(i = 0; i < BD.nNota; i++)
        if(BD.nota[i].est < 0 || BD.nota[i].est >= BD.nEst ||
           BD.nota[i].carga < 0 || BD.nota[i].carga >= BD.nCar ||
           !existeEvaluacion(BD.nota[i].carga, BD.nota[i].eval))
            return 0;
    return 1;
}

// Carga el archivo
int cargarDatos(void){
    FILE *f;
    char linea[300];
    int ok = 1, carga = -1;

    iniciarBase();
    f = fopen(ARCHIVO_DATOS, "r");
    if(f == NULL)
        return 1;

    // la primera linea debe ser la firma
    if(fgets(linea, sizeof(linea), f) == NULL || strncmp(linea, FIRMA_DATOS, strlen(FIRMA_DATOS)) != 0)
        ok = 0;

    while(ok && fgets(linea, sizeof(linea), f) != NULL){
        if(linea[0] == '\n' || linea[0] == '\0')
            continue;
        ok = leerLinea(linea, &carga);
    }
    fclose(f);

    if(!ok || !referenciasValidas()){
        iniciarBase();
        return -1;
    }
    return 0;
}

// Guarda y avisa si fallo
int persistir(void){
    if(guardarDatos())
        return 1;
    mensajeError("No se pudo guardar la información.\nVerifique que el archivo no esté abierto en otro programa\ny que haya espacio en disco.");
    return 0;
}

// Guarda y muestra Guardado correctamente
void guardado(void){
    if(persistir())
        mensajeAviso("Guardado correctamente.");
}

// ---------- Textos para mostrar ----------

// Nombre corto de una seccion
char *nomSec(int id){
    static char texto[16];
    if(id < 0 || id >= BD.nSec)
        strcpy(texto, "-");
    else
        sprintf(texto, "T%d-%c", BD.sec[id].trayecto, BD.sec[id].letra);
    return texto;
}

// Materia y seccion de una carga
char *descCarga(int c){
    static char texto[100];
    Seccion s = BD.sec[BD.car[c].seccion];
    sprintf(texto, "%s - T%d-%c", BD.car[c].materia, s.trayecto, s.letra);
    return texto;
}

// Igual que descCarga() pero largo, por ejemplo "Matematica - Trayecto 1 - Sección A"
char *descCargaLarga(int c){
    static char texto[120];
    Seccion s = BD.sec[BD.car[c].seccion];
    sprintf(texto, "%s - Trayecto %d - Sección %c", BD.car[c].materia, s.trayecto, s.letra);
    return texto;
}

char *docenteDeCarga(int c){
    return BD.doc[BD.car[c].docente].nombre;
}

// ---------- Busquedas (busqueda secuencial) ----------

int buscarEstudianteCedula(char *cedula){
    int i;
    for(i = 0; i < BD.nEst; i++)
        if(strcmp(BD.est[i].cedula, cedula) == 0)
            return i;
    return -1;
}

int buscarDocenteCedula(char *cedula){
    int i;
    for(i = 0; i < BD.nDoc; i++)
        if(strcmp(BD.doc[i].cedula, cedula) == 0)
            return i;
    return -1;
}

int buscarSeccion(int trayecto, char letra){
    int i;
    for(i = 0; i < BD.nSec; i++)
        if(BD.sec[i].trayecto == trayecto && BD.sec[i].letra == letra)
            return i;
    return -1;
}

// Una cedula identifica a una sola persona en todo el sistema. Devuelve 1 si
// ya la usa alguien distinto al estudiante "est" o al docente "doc" que se edita
int cedulaOcupada(char *cedula, int est, int doc){
    int e = buscarEstudianteCedula(cedula);
    int d = buscarDocenteCedula(cedula);

    if(e >= 0 && e != est)
        return 1;
    if(d >= 0 && d != doc)
        return 1;
    return 0;
}

// ---------- Validacion de los datos que se escriben ----------

// Devuelve el mensaje de error, o NULL si el dato esta bien. "id" es el
// estudiante o docente que se edita (-1 si es nuevo)
char *validarDato(int tipo, char *valor, int id){
    int n = strlen(valor);

    switch(tipo){
        case VAL_NOMBRE:
            if(largoTexto(valor) < 3)
                return "Escriba el nombre y apellido (mínimo 3 caracteres).";
            break;
        case VAL_CEDULA_EST:
        case VAL_CEDULA_DOC:
            if(n < 6 || n > CAR_CEDULA)
                return "La cédula debe tener entre 6 y 9 dígitos.";
            if(tipo == VAL_CEDULA_EST && cedulaOcupada(valor, id, -1))
                return "Esta cédula ya existe.";
            if(tipo == VAL_CEDULA_DOC && cedulaOcupada(valor, -1, id))
                return "Esta cédula ya existe.";
            break;
        case VAL_TELEFONO:
            if(n > 0 && (n < 7 || n > CAR_TELEFONO))
                return "El teléfono debe tener entre 7 y 15 dígitos (o déjelo vacío).";
            break;
        case VAL_CLAVE:
            if(n < 4)
                return "La contraseña debe tener al menos 4 caracteres.";
            break;
        case VAL_MATERIA:
            if(largoTexto(valor) < 2)
                return "Escriba el nombre de la materia (mínimo 2 caracteres).";
            break;
    }
    return NULL;
}

// ---------- Conteos ----------

int contarEstudiantesSeccion(int sec){
    int i, n = 0;
    for(i = 0; i < BD.nEst; i++)
        if(BD.est[i].seccion == sec)
            n++;
    return n;
}

int contarCargasSeccion(int sec){
    int i, n = 0;
    for(i = 0; i < BD.nCar; i++)
        if(BD.car[i].seccion == sec)
            n++;
    return n;
}

int contarCargasDocente(int d){
    int i, n = 0;
    for(i = 0; i < BD.nCar; i++)
        if(BD.car[i].docente == d)
            n++;
    return n;
}

int contarNotasEstudiante(int est){
    int i, n = 0;
    for(i = 0; i < BD.nNota; i++)
        if(BD.nota[i].est == est)
            n++;
    return n;
}

int contarNotasCarga(int car){
    int i, n = 0;
    for(i = 0; i < BD.nNota; i++)
        if(BD.nota[i].carga == car)
            n++;
    return n;
}

// Notas que el estudiante tiene en las cargas de una seccion
int contarNotasEstudianteSeccion(int est, int sec){
    int i, n = 0;
    for(i = 0; i < BD.nNota; i++)
        if(BD.nota[i].est == est && BD.car[BD.nota[i].carga].seccion == sec)
            n++;
    return n;
}

// Busca otra carga con la misma materia en la seccion
int conflictoCarga(char *materia, int sec, int ignorar){
    int i;
    for(i = 0; i < BD.nCar; i++)
        if(i != ignorar && BD.car[i].seccion == sec && compararTexto(BD.car[i].materia, materia) == 0)
            return i;
    return -1;
}

// ---------- Ordenamiento ----------

// Compara dos registros segun el tipo de orden
int comparar(int tipo, int a, int b){
    switch(tipo){
        case ORDEN_ESTUDIANTES:
            return compararTexto(BD.est[a].nombre, BD.est[b].nombre);
        case ORDEN_DOCENTES:
            return compararTexto(BD.doc[a].nombre, BD.doc[b].nombre);
        case ORDEN_SECCIONES:
            if(BD.sec[a].trayecto != BD.sec[b].trayecto)
                return BD.sec[a].trayecto - BD.sec[b].trayecto;
            return BD.sec[a].letra - BD.sec[b].letra;
        case ORDEN_CARGAS:
            return compararTexto(BD.car[a].materia, BD.car[b].materia);
    }
    return 0;
}

// Ordena un arreglo de posiciones con el metodo de la burbuja
void ordenar(int ids[], int n, int tipo){
    int i, j, aux;

    for(i = 0; i < n - 1; i++){
        for(j = 0; j < n - 1 - i; j++){
            if(comparar(tipo, ids[j], ids[j + 1]) > 0){
                aux = ids[j];
                ids[j] = ids[j + 1];
                ids[j + 1] = aux;
            }
        }
    }
}

// Estudiantes de una seccion (o todos si sec es -1), por orden alfabetico
// Deja las posiciones en ids y devuelve cuantos son
int estudiantesDeSeccion(int sec, int ids[]){
    int i, n = 0;
    for(i = 0; i < BD.nEst; i++)
        if(sec < 0 || BD.est[i].seccion == sec){
            ids[n] = i;
            n++;
        }
    ordenar(ids, n, ORDEN_ESTUDIANTES);
    return n;
}

// Cargas de una seccion, por materia
int cargasDeSeccion(int sec, int ids[]){
    int i, n = 0;
    for(i = 0; i < BD.nCar; i++)
        if(BD.car[i].seccion == sec){
            ids[n] = i;
            n++;
        }
    ordenar(ids, n, ORDEN_CARGAS);
    return n;
}

// Cargas de un docente, por materia
int cargasDeDocente(int d, int ids[]){
    int i, n = 0;
    for(i = 0; i < BD.nCar; i++)
        if(BD.car[i].docente == d){
            ids[n] = i;
            n++;
        }
    ordenar(ids, n, ORDEN_CARGAS);
    return n;
}

// ---------- Plan de evaluacion y notas ----------

int totalPlan(int c){
    int i, total = 0;
    for(i = 0; i < BD.car[c].nEval; i++)
        total = total + BD.car[c].eval[i].pct;
    return total;
}

int planCompleto(int c){
    return BD.car[c].nEval > 0 && totalPlan(c) == 100;
}

// Posicion de la nota de un estudiante en una evaluacion, o -1
int indiceNota(int est, int car, int ev){
    int i;
    for(i = 0; i < BD.nNota; i++)
        if(BD.nota[i].est == est && BD.nota[i].carga == car && BD.nota[i].eval == ev)
            return i;
    return -1;
}

// Guarda o cambia una nota. Devuelve 0 si ya no caben mas notas
int ponerNota(int est, int car, int ev, double valor){
    int i = indiceNota(est, car, ev);
    if(i < 0){
        if(BD.nNota >= MAX_NOTAS)
            return 0;
        i = BD.nNota;
        BD.nNota++;
        BD.nota[i].est = est;
        BD.nota[i].carga = car;
        BD.nota[i].eval = ev;
    }
    BD.nota[i].valor = valor;
    return 1;
}

// Borra la nota de la posicion i: la ultima nota pasa a ocupar su lugar
void borrarNota(int i){
    BD.nNota--;
    BD.nota[i] = BD.nota[BD.nNota];
}

void quitarNota(int est, int car, int ev){
    int i = indiceNota(est, car, ev);
    if(i >= 0)
        borrarNota(i);
}

void quitarNotasEvaluacion(int car, int ev){
    int i = 0;
    while(i < BD.nNota){
        if(BD.nota[i].carga == car && BD.nota[i].eval == ev)
            borrarNota(i);
        else
            i++;
    }
}

// Calcula la nota final: suma de cada nota por su porcentaje. Devuelve 1 si
// el estudiante tiene al menos una nota y 0 si no tiene ninguna
int calcularFinal(int est, int car, double *final){
    int e, j, cuantas = 0;
    double suma = 0;

    for(e = 0; e < BD.car[car].nEval; e++){
        j = indiceNota(est, car, BD.car[car].eval[e].id);
        if(j >= 0){
            suma = suma + BD.nota[j].valor * BD.car[car].eval[e].pct / 100.0;
            cuantas++;
        }
    }
    *final = suma;
    return cuantas > 0;
}

// Texto de la nota final: "Sin plan", "-" (sin notas) o la nota, por ejemplo "14.5"
void textoFinal(int est, int car, char *texto){
    double fin;

    if(BD.car[car].nEval == 0)
        strcpy(texto, "Sin plan");
    else if(!calcularFinal(est, car, &fin))
        strcpy(texto, "-");
    else
        sprintf(texto, "%.1f", fin);
}

// Convierte un texto como "15,5" o "15.5" en numero. Devuelve 0 si no es un numero
int leerDecimal(char *txt, double *valor){
    char t[32];
    int i, puntos = 0, digitos = 0;

    if(strlen(txt) == 0 || strlen(txt) > 10)
        return 0;
    strcpy(t, txt);
    for(i = 0; t[i] != '\0'; i++){
        if(t[i] == ',')
            t[i] = '.';
        if(t[i] == '.')
            puntos++;
        else if(isdigit((unsigned char)t[i]))
            digitos++;
        else
            return 0;
    }
    if(puntos > 1 || digitos == 0)
        return 0;
    *valor = atof(t);
    return 1;
}

// ---------- Eliminacion ----------
// Al eliminar un registro, los que estan despues se corren un lugar hacia
// atras y se corrigen las posiciones que apuntaban a ellos

void eliminarEstudiante(int id){
    int i;

    for(i = BD.nNota - 1; i >= 0; i--)          // primero sus notas
        if(BD.nota[i].est == id)
            borrarNota(i);

    for(i = id; i < BD.nEst - 1; i++)
        BD.est[i] = BD.est[i + 1];
    BD.nEst--;

    for(i = 0; i < BD.nNota; i++)
        if(BD.nota[i].est > id)
            BD.nota[i].est--;
}

void eliminarCarga(int c){
    int i;

    for(i = BD.nNota - 1; i >= 0; i--)          // primero las notas de la carga
        if(BD.nota[i].carga == c)
            borrarNota(i);

    for(i = c; i < BD.nCar - 1; i++)
        BD.car[i] = BD.car[i + 1];
    BD.nCar--;

    for(i = 0; i < BD.nNota; i++)
        if(BD.nota[i].carga > c)
            BD.nota[i].carga--;
}

// Elimina al docente con sus cargas y las notas de esas cargas
void eliminarDocente(int d){
    int i;

    for(i = BD.nCar - 1; i >= 0; i--)
        if(BD.car[i].docente == d)
            eliminarCarga(i);

    for(i = d; i < BD.nDoc - 1; i++)
        BD.doc[i] = BD.doc[i + 1];
    BD.nDoc--;

    for(i = 0; i < BD.nCar; i++)
        if(BD.car[i].docente > d)
            BD.car[i].docente--;
}

// Solo se llama con la seccion vacia (sin estudiantes ni cargas)
void eliminarSeccion(int s){
    int i;

    for(i = s; i < BD.nSec - 1; i++)
        BD.sec[i] = BD.sec[i + 1];
    BD.nSec--;

    for(i = 0; i < BD.nEst; i++)
        if(BD.est[i].seccion > s)
            BD.est[i].seccion--;
    for(i = 0; i < BD.nCar; i++)
        if(BD.car[i].seccion > s)
            BD.car[i].seccion--;
}

#endif
