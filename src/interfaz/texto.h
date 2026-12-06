#ifndef TEXTO_H
#define TEXTO_H

// Funciones para trabajar con textos. En UTF-8 las letras con acento y la ñ
// ocupan 2 bytes: el primero es 195 y el segundo esta entre 128 y 191

// Cuenta las letras de un texto (el segundo byte de una letra con acento no se cuenta)
int largoTexto(char *s){
    int i, n = 0;
    for(i = 0; s[i] != '\0'; i++){
        unsigned char c = s[i];
        if(c < 128 || c >= 192)
            n++;
    }
    return n;
}

// Borra la ultima letra del texto (1 byte, o 2 si tiene acento)
void borrarUltima(char *s){
    int n = strlen(s);
    if(n == 0)
        return;
    n--;
    if((unsigned char)s[n] >= 128 && (unsigned char)s[n] < 192 && n > 0)
        n--;
    s[n] = '\0';
}

// Agrega una letra al final del texto. Las letras del 192 al 255
// (á, é, ñ, ...) se guardan como dos bytes: 195 y la letra - 64
void agregarLetra(char *s, int letra){
    int n = strlen(s);
    if(letra < 128){
        s[n] = letra;
        s[n + 1] = '\0';
    }else{
        s[n] = (char)195;
        s[n + 1] = (char)(letra - 64);
        s[n + 2] = '\0';
    }
}

// Compara dos textos sin importar mayusculas. Devuelve <0, 0 o >0 como strcmp
int compararTexto(char *a, char *b){
    int i = 0;
    while(a[i] != '\0' && tolower((unsigned char)a[i]) == tolower((unsigned char)b[i]))
        i++;
    return tolower((unsigned char)a[i]) - tolower((unsigned char)b[i]);
}

// Quita los espacios del inicio y del final
void recortar(char *s){
    int i = 0, j, n;

    while(s[i] == ' ')
        i++;
    for(j = 0; s[i + j] != '\0'; j++)
        s[j] = s[i + j];
    s[j] = '\0';

    n = strlen(s);
    while(n > 0 && s[n - 1] == ' '){
        n--;
        s[n] = '\0';
    }
}

// Agrega un texto a la linea ocupando "ancho" letras (se corta o se rellena
// con espacios) y deja un espacio de separacion para la siguiente columna
void agregarCol(char *linea, char *txt, int ancho){
    int n = strlen(linea), letras = 0, i = 0;

    while(txt[i] != '\0' && letras < ancho){
        unsigned char c = txt[i];
        linea[n++] = txt[i++];
        if(c >= 192)                // letra con acento: copiar su segundo byte
            linea[n++] = txt[i++];
        letras++;
    }
    while(letras <= ancho){
        linea[n++] = ' ';
        letras++;
    }
    linea[n] = '\0';
}

// Escribe un texto en pantalla ocupando exactamente "ancho" letras
void escribirAncho(char *texto, int ancho){
    int i = 0, letras = 0;

    while(texto[i] != '\0' && letras < ancho){
        unsigned char c = texto[i];
        putchar(texto[i++]);
        if(c >= 192 && texto[i] != '\0')
            putchar(texto[i++]);
        letras++;
    }
    while(letras < ancho){
        putchar(' ');
        letras++;
    }
}

// Dice si el texto esta escrito todo en mayusculas
int todoMayusculas(char *texto){
    int i;
    for(i = 0; texto[i] != '\0'; i++)
        if(islower((unsigned char)texto[i]))
            return 0;
    return 1;
}

// Pasa un titulo escrito en mayusculas a estilo oracion, con sus acentos:
// "REGISTRAR ESTUDIANTE" queda "Registrar estudiante". Si el titulo ya trae
// minusculas (por ejemplo el nombre de una evaluacion) se deja como esta
void tituloOracion(char *entrada, char *salida, int capacidad){
    int i, primera = 1;

    if(!todoMayusculas(entrada)){
        snprintf(salida, capacidad, "%s", entrada);
        return;
    }
    for(i = 0; entrada[i] != '\0' && i < capacidad - 1; i++){
        unsigned char c = entrada[i];
        salida[i] = entrada[i];
        if(c == 195 && entrada[i + 1] != '\0' && i < capacidad - 2){
            unsigned char siguiente = entrada[i + 1];
            // Á É Í Ó Ú Ñ (128 a 158 en el segundo byte) pasan a minuscula
            if(!primera && siguiente >= 128 && siguiente <= 158 && siguiente != 151)
                siguiente = siguiente + 32;
            i++;
            salida[i] = siguiente;
            primera = 0;
        }else if(isalpha(c)){
            salida[i] = primera ? toupper(c) : tolower(c);
            primera = 0;
        }
    }
    salida[i] = '\0';
}

#endif
