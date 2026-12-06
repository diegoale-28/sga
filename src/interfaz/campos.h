#ifndef CAMPOS_H
#define CAMPOS_H

// Campos de texto: cada dato se escribe dentro de una caja. La caja del campo
// que se esta escribiendo va en cian y las demas en gris

// Tipos de campo para leerTexto()
#define TXT_LIBRE 0
#define TXT_DIGITOS 1
#define TXT_DECIMAL 2
#define TXT_CLAVE 3

// Tipos de dato para validarDato() (la funcion esta en datos.h)
#define VAL_NOMBRE 1
#define VAL_CEDULA_EST 2
#define VAL_CEDULA_DOC 3
#define VAL_TELEFONO 4
#define VAL_CLAVE 5
#define VAL_MATERIA 6

#define MAX_CAMPOS 8

char *validarDato(int tipo, char *valor, int id);

// Campo dibujado en la pantalla actual
typedef struct{
    int fila, maximo, tipo;
    char etiqueta[100], valor[180];
} CampoVista;

CampoVista camposVista[MAX_CAMPOS];

// Dice si una tecla se acepta en un campo del tipo indicado. En los textos
// no se aceptan '|' (separa los datos en sistema.txt) ni los signos que no
// pueden ir en el nombre de un archivo, porque el acta se guarda con el
// nombre de la materia
int letraValida(int letra, int tipo){
    if(letra < 32)
        return 0;
    if(tipo == TXT_DIGITOS)
        return letra >= '0' && letra <= '9';
    if(tipo == TXT_DECIMAL)
        return (letra >= '0' && letra <= '9') || letra == '.' || letra == ',';
    if(tipo == TXT_CLAVE)
        return letra > 32 && letra < 127;
    // TXT_LIBRE: letras, numeros, signos y vocales con acento o ñ
    if(strchr("|\\/:*?\"<>", letra) != NULL)
        return 0;
    if(letra < 127)
        return 1;
    return letra >= 192 && letra <= 255 && letra != 215 && letra != 247;
}

// Escribe el valor de un campo; las contrasenas se ven como asteriscos
void escribirValor(char *valor, int oculto){
    int i;
    printf("%s", BLANCO);
    if(oculto){
        for(i = 0; i < largoTexto(valor); i++)
            printf("*");
    }else{
        printf("%s", valor);
    }
    printf("%s", RESET);
}

// Dibuja el campo y sus bordes compartidos
void cajaCampo(int fila, int col, int ancho, char *color, char *valor, int oculto,
               int unidoArriba, int unidoAbajo){
    bordeUI(fila - 1, col, ancho, unidoArriba ? "├" : "╭", unidoArriba ? "┤" : "╮", color);
    gotoxy(col, fila);
    printf("%s│%*s│%s", color, ancho - 2, "", RESET);
    bordeUI(fila + 1, col, ancho, unidoAbajo ? "├" : "╰", unidoAbajo ? "┤" : "╯", color);
    gotoxy(col + 2, fila);
    escribirValor(valor, oculto);
}

// Lee un texto en la fila y columna indicadas. "buf" puede traer un valor
// inicial y debe tener espacio para maxLetras * 2 + 1 bytes
// Devuelve 1 si se pulsa Enter y 0 si se pulsa Esc
int leerTexto(int fila, int col, char *buf, int maxLetras, int tipo){
    int i, k, letras;

    mostrarCursor(1);
    while(1){
        letras = largoTexto(buf);

        gotoxy(col, fila);
        printf("%s", BLANCO);
        if(tipo == TXT_CLAVE){
            for(i = 0; i < letras; i++)
                printf("*");
        }else{
            printf("%s", buf);
        }
        for(i = letras; i < maxLetras; i++)
            printf(" ");
        printf(" %s", RESET);
        gotoxy(col + letras, fila);

        k = obtenerTecla();
        if(k == TECLA_ENTER){
            mostrarCursor(0);
            return 1;
        }
        if(k == TECLA_ESC){
            mostrarCursor(0);
            return 0;
        }
        if(k == TECLA_BORRAR)
            borrarUltima(buf);
        else if(letras < maxLetras && letraValida(k, tipo))
            agregarLetra(buf, k);
    }
}

// Dibuja todos los campos de la pantalla; "activo" es el que se esta
// escribiendo (-1 si ninguno). El activo se dibuja de ultimo para que su
// color quede en los bordes que comparte con otro campo
void dibujarCampos(int activo){
    int i, j, paso, arriba, abajo;
    CampoVista *c;

    for(paso = 0; paso < 2; paso++){
        for(i = 0; i < cantidadCamposVista; i++){
            if((i == activo) != (paso == 1))
                continue;
            c = &camposVista[i];
            arriba = 0;
            abajo = 0;
            for(j = 0; j < cantidadCamposVista; j++){
                if(camposVista[j].fila == c->fila - 2)
                    arriba = 1;
                if(camposVista[j].fila == c->fila + 2)
                    abajo = 1;
            }
            gotoxy(6, c->fila);
            printf("%24s", "");
            escribirEn(c->fila, 6, i == activo ? CIAN : BLANCO, c->etiqueta);
            cajaCampo(c->fila, 30, 46, i == activo ? CIAN : BORDE, c->valor, c->tipo == TXT_CLAVE,
                      arriba, abajo);
        }
    }
}

// Registra (o actualiza) un campo de la pantalla y lo dibuja. La etiqueta
// se guarda sin los dos puntos del final
void vistaCampo(int fila, char *etiqueta, char *valor, int maximo, int tipo){
    int i, n;

    for(i = 0; i < cantidadCamposVista && camposVista[i].fila != fila; i++)
        ;
    if(i == MAX_CAMPOS)
        return;
    if(i == cantidadCamposVista)
        cantidadCamposVista++;
    camposVista[i].fila = fila;
    camposVista[i].maximo = maximo;
    camposVista[i].tipo = tipo;
    snprintf(camposVista[i].etiqueta, sizeof(camposVista[i].etiqueta), "%s", etiqueta);
    recortar(camposVista[i].etiqueta);
    n = strlen(camposVista[i].etiqueta);
    if(n > 0 && camposVista[i].etiqueta[n - 1] == ':')
        camposVista[i].etiqueta[n - 1] = '\0';
    snprintf(camposVista[i].valor, sizeof(camposVista[i].valor), "%s", valor);
    dibujarCampos(-1);
}

// Escribe la etiqueta del campo, su caja, y lee su valor
int pedir(int fila, char *etiqueta, char *buf, int maxLetras, int tipo){
    int i, resultado;

    vistaCampo(fila, etiqueta, buf, maxLetras, tipo);
    for(i = 0; i < cantidadCamposVista && camposVista[i].fila != fila; i++)
        ;
    dibujarCampos(i);
    resultado = leerTexto(fila, 32, buf, maxLetras, tipo);
    vistaCampo(fila, etiqueta, buf, maxLetras, tipo);
    return resultado;
}

// Igual que pedir(), pero repite la pregunta hasta que el dato sea valido
// "validacion" es uno de los VAL_... e "id" el registro que se edita (-1 si es nuevo)
// Devuelve 0 si se cancela con Esc
int pedirValidado(int fila, char *etiqueta, char *buf, int maxLetras, int tipo, int validacion, int id){
    char *error;

    while(1){
        if(!pedir(fila, etiqueta, buf, maxLetras, tipo))
            return 0;
        recortar(buf);
        error = validarDato(validacion, buf, id);
        if(error == NULL){
            estado(RESET, "");
            return 1;
        }
        estado(ROJO, error);
    }
}

#endif
