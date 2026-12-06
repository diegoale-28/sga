#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <conio.h>
#include <ctype.h>
#include <math.h>
#include <time.h>
#include <windows.h>
#include <direct.h>

// nucleo: consola, ventana, reloj y teclado
#include "src/nucleo/colores.h"
#include "src/nucleo/gotoxy.h"
#include "src/nucleo/paleta.h"
#include "src/nucleo/ventana.h"
#include "src/nucleo/reloj.h"
#include "src/nucleo/teclas.h"

// interfaz: textos, marco, icono, pantallas, carga, opciones, campos y listas
#include "src/interfaz/texto.h"
#include "src/interfaz/marco.h"
#include "src/interfaz/icono.h"
#include "src/interfaz/titulo.h"
#include "src/interfaz/ui.h"
#include "src/interfaz/carga.h"
#include "src/interfaz/opciones.h"
#include "src/interfaz/campos.h"
#include "src/interfaz/lista.h"

// datos: registros, archivo de texto y consultas
#include "src/datos/datos.h"

// modulos funcionales
#include "src/secciones/secciones.h"
#include "src/estudiantes/estudiantes.h"
#include "src/docentes/docentes.h"
#include "src/actas/actas.h"
#include "src/configuracion/config.h"
#include "src/panel_docente/docente.h"
#include "src/plan_evaluacion/plan.h"
#include "src/calificaciones/calificaciones.h"

// sesion, menus y arranque
#include "src/sesion/sesion.h"
#include "src/menus/menu.h"
#include "src/menus/menup.h"
#include "src/aplicacion/aplicacion.h"

int main(void){
    ejecutarAplicacion();
    return 0;
}
