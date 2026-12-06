#ifndef UI_H
#define UI_H

// Pantallas y mensajes que usan todos los modulos

#define FILA_TITULO 6
#define FILA_CONTEXTO 7
#define FILA_ESTADO 21

int cantidadCamposVista = 0;    // campos dibujados en la pantalla actual (campos.h)

// ---------- Escribir en pantalla ----------

void escribirEn(int fila, int col, char *color, char *txt){
    gotoxy(col, fila);
    printf("%s%s%s", color, txt, RESET);
}

void centrar(int fila, char *color, char *txt){
    escribirEn(fila, (CONSOLA_ANCHO - largoTexto(txt)) / 2, color, txt);
}

// Centra un texto de varias lineas separadas por \n, una debajo de otra
void centrarLineas(int fila, char *color, char *txt){
    char linea[200];
    int i, n = 0;

    for(i = 0; ; i++){
        if(txt[i] == '\n' || txt[i] == '\0'){
            linea[n] = '\0';
            if(n > 0)
                centrar(fila, color, linea);
            fila++;
            n = 0;
            if(txt[i] == '\0')
                break;
        }else{
            linea[n++] = txt[i];
        }
    }
}

// Borra las filas indicadas dentro del marco
void limpiarFilas(int desde, int hasta){
    int f;
    for(f = desde; f <= hasta; f++){
        gotoxy(1, f);
        printf("%78s", "");
    }
}

// ---------- Titulos ----------

// Titulos de los modulos
typedef struct{
    char *clave, *titulo;
} TituloPantalla;

TituloPantalla TITULOS[] = {
    {"MENÚ ADMINISTRADOR", "Panel de administración"},
    {"ESTUDIANTES", "Gestión de estudiantes"},
    {"DOCENTES", "Gestión de docentes"},
    {"SECCIONES", "Gestión de secciones"},
    {"ACTAS Y REPORTES", "Actas y reportes"},
    {"INICIAR SESIÓN", "Iniciar sesión"},
    {"CAMBIAR CONTRASEÑA", "Cambiar contraseña"},
    {"REGISTRAR ESTUDIANTE", "Registrar estudiante"},
    {"EDITAR ESTUDIANTE", "Editar estudiante"},
    {"ELIMINAR ESTUDIANTE", "Eliminar estudiante"},
    {"CONSULTAR ESTUDIANTES", "Consultar estudiantes"},
    {"ESTUDIANTE", "Datos del estudiante"},
    {"REGISTRAR DOCENTE", "Registrar docente"},
    {"EDITAR DOCENTE", "Editar docente"},
    {"ELIMINAR DOCENTE", "Eliminar docente"},
    {"CONSULTAR DOCENTES", "Consultar docentes"},
    {"DOCENTE", "Datos del docente"},
    {"REGISTRAR SECCIÓN", "Registrar sección"},
    {"EDITAR SECCIÓN", "Editar sección"},
    {"ELIMINAR SECCIÓN", "Eliminar sección"},
    {"CONSULTAR SECCIONES", "Consultar secciones"},
    {"SECCIÓN", "Datos de la sección"},
    {"CONSULTAR ACTA", "Consultar acta"},
    {"EXPORTAR ACTA", "Exportar acta"},
    {"CONFIRMAR REGISTRO", "Confirmar registro"},
    {"CONFIRMAR CAMBIOS", "Confirmar cambios"}
};

// Escribe el titulo centrado o alineado a una columna
void escribirTitulo(char *seccion, int col){
    char rotulo[180], *texto = rotulo;
    int i;

    for(i = 0; i < (int)(sizeof(TITULOS) / sizeof(TITULOS[0])); i++){
        if(strcmp(seccion, TITULOS[i].clave) == 0){
            texto = TITULOS[i].titulo;
            break;
        }
    }
    if(texto == rotulo)
        tituloOracion(seccion, rotulo, sizeof(rotulo));
    if(col < 0)
        centrar(FILA_TITULO, NEGRITA BLANCO, texto);
    else
        escribirEn(FILA_TITULO, col, NEGRITA BLANCO, texto);
}

// Prepara el marco y el contexto
void pantalla(char *seccion, char *contexto){
    cantidadCamposVista = 0;
    mostrarCursor(0);
    limpiarPantalla();
    dibujarMarco();
    titulo();
    if(seccion != NULL)
        escribirTitulo(seccion, -1);
    if(contexto != NULL)
        centrar(FILA_CONTEXTO, CIAN, contexto);

}

// Mensaje de una linea en la parte de abajo (se usa para los errores de los campos)
void estado(char *color, char *txt){
    limpiarFilas(FILA_ESTADO, FILA_ESTADO);
    if(txt[0] != '\0')
        centrar(FILA_ESTADO, color, txt);
}

// Etiqueta en azul de acento y su valor al lado
void campoInfo(int fila, char *etiqueta, char *valor){
    escribirEn(fila, 14, CIAN, etiqueta);
    escribirEn(fila, 30, RESET, valor);
}

// Resumen de los datos antes de guardar: una tarjeta con una fila por dato
void resumenDatos(char *etiquetas[], char *valores[], int n){
    char color[40];
    int i;

    cajaTarjeta(9, 10, 60, n * 2 + 2, BORDE);
    for(i = 0; i < n; i++){
        sprintf(color, "%s%s", CIAN, FONDO_TARJETA);
        escribirEn(10 + i * 2, 12, color, etiquetas[i]);
        sprintf(color, "%s%s", BLANCO, FONDO_TARJETA);
        escribirEn(10 + i * 2, 28, color, valores[i]);
    }
}

// ---------- Mensajes ----------

// Espera hasta que se pulse Esc. Asi se sale de los mensajes y de las
// pantallas de consulta, igual que de todo lo demas
void esperarEsc(void){
    while(obtenerTecla() != TECLA_ESC)
        ;
}

// Mensajes en la misma superficie del sistema. El color semantico queda
// en el titulo, sin superponer tarjetas ni dejar restos de la carga
void mostrarMensaje(char *color, char *etiqueta, char *txt){
    int i, lineas = 1;
    for(i = 0; txt[i] != '\0'; i++)
        if(txt[i] == '\n') lineas++;

    limpiarFilas(FILA_DIVISION + 1, CONSOLA_ALTO - 2);
    mostrarCursor(0);
    centrar(8, color, etiqueta);
    centrarLineas(13 - lineas / 2, BLANCO, txt);
    bordeUI(18, 28, 24, "─", "─", BORDE);
    centrar(20, CIAN, "[ Esc ]  Volver");
    esperarEsc();
}

void mensajeAviso(char *txt){
    mostrarMensaje(VERDE, "Correcto", txt);
}

void mensajeError(char *txt){
    mostrarMensaje(ROJO, "Revise los datos", txt);
}

void mensajeInfo(char *txt){
    mostrarMensaje(CIAN, "Información", txt);
}

#endif
