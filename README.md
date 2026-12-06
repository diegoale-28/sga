# SGA — Sistema de Gestión Académica

Aplicación de escritorio para Windows que administra secciones, docentes, planes de evaluación, notas y actas de una institución académica.

Está escrita en **C**, sin frameworks, sin base de datos y sin librerías de interfaz. Todo lo que se ve en pantalla — ventanas, marcos, tablas, menús navegables con el teclado, paleta de colores, pantalla de carga y reloj — está construido desde cero sobre la API de consola de Windows.

![C](https://img.shields.io/badge/lenguaje-C-A8B9CC?style=flat-square&logo=c&logoColor=black)
![Windows](https://img.shields.io/badge/plataforma-Windows-0078D6?style=flat-square&logo=windows&logoColor=white)
![dependencias](https://img.shields.io/badge/dependencias-0-2ea44f?style=flat-square)
[![build](https://github.com/diegoale-28/sga/actions/workflows/build.yml/badge.svg)](https://github.com/diegoale-28/sga/actions/workflows/build.yml)

---

## Qué hace

| Rol | Puede |
|---|---|
| **Administrador** | Gestionar estudiantes, docentes y secciones · consultar actas y reportes · cambiar su contraseña |
| **Docente** | Elegir su materia · definir el plan de evaluación con sus porcentajes · registrar y corregir notas · ver y exportar el acta de su sección |

El sistema calcula la nota definitiva con los pesos del plan de evaluación, valida cada nota en la escala de 0 a 20 y exporta el acta de la sección a un archivo de texto listo para imprimir.

## Interfaz

La interfaz es el corazón del proyecto. No usa `ncurses` ni ninguna biblioteca gráfica: hay un motor propio de pantalla en `src/interfaz` y `src/nucleo`.

- **Ventanas y marcos** dibujados con caracteres, con bordes, títulos y sombras.
- **Menús** que se recorren con las flechas, con opción marcada, opciones secundarias y distribución en columnas.
- **Campos de texto** con validación por tipo: solo dígitos, solo letras, longitud máxima, cédula, teléfono.
- **Listas** con desplazamiento, selección y contador de registros.
- **Pantalla de carga** animada y reloj en la cabecera.
- **Consola redimensionada** al arrancar: el programa ajusta el tamaño de la ventana y la fuente, bloquea el redimensionado y alterna pantalla completa con **F11**.
- **Avisos de estado** en color: guardado, error, advertencia y confirmación.
- **Logo** del sistema dibujado en bloques de color dentro de la consola, además del icono de la aplicación.

## Arquitectura

El proyecto es *header-only*: la lógica vive en cabeceras organizadas por responsabilidad y `main.c` es el único archivo de compilación.

```
main.c                     Punto de entrada: incluye el sistema en orden y arranca la app

src/
├── nucleo/                Base del motor de consola
│   ├── ventana.h            Tamaño de ventana, fuente, pantalla completa, cursor
│   ├── gotoxy.h             Posicionamiento del cursor
│   ├── colores.h            Colores y estilos de texto
│   ├── paleta.h             Paleta de la aplicación
│   ├── teclas.h             Lectura de teclado: flechas, Enter, Esc, F11
│   └── reloj.h              Reloj de la cabecera
├── interfaz/              Componentes visuales reutilizables
│   ├── ui.h                 Pantalla, marcos, cajas, títulos, bordes
│   ├── texto.h              Escritura, centrado, ajuste y recorte de texto
│   ├── marco.h              Estructura de la pantalla
│   ├── opciones.h           Menús
│   ├── campos.h             Campos de entrada con validación
│   ├── lista.h              Listas con desplazamiento
│   ├── carga.h              Pantalla de carga
│   ├── icono.h              Logo en bloques
│   └── titulo.h             Títulos de sección
├── datos/                 Modelo y persistencia
│   └── datos.h              Estructuras, archivo de texto, cifrado de contraseña
├── sesion/                Inicio y cierre de sesión, roles
├── estudiantes/           Altas, bajas, cambios y consultas de estudiantes
├── docentes/              Gestión de docentes
├── secciones/             Secciones y trayectos
├── plan_evaluacion/       Plan de evaluación y porcentajes por materia
├── calificaciones/        Registro y corrección de notas
├── actas/                 Actas por sección, detalle de notas y exportación
├── panel_docente/         Panel del docente
├── configuracion/         Cambio de contraseña
├── menus/                 Menú principal y menús de cada rol
└── aplicacion/            Arranque, carga de datos y ciclo principal

recursos/
├── icono.rc               Recurso del icono
└── SGA.ico                Icono de la aplicación
```

## Compilar

Requisitos: **Windows** y **MinGW-w64** (MSYS2, UCRT64).

```bash
make
./SGA.exe
```

Sin `make`, compila directo desde PowerShell:

```powershell
windres -I recursos recursos/icono.rc -O coff -o recursos/icono.res
gcc -std=c11 -Wall -Wextra -O2 main.c recursos/icono.res -o SGA.exe -static
./SGA.exe
```

También existe `build.bat` para compilar con doble clic.

## Uso

Al arrancar por primera vez el sistema crea su archivo de datos con el usuario administrador `admin` y contraseña `admin`. Cámbiala desde **Menú administrador → Cambiar contraseña**.

Los datos se guardan en `datos/sistema.txt`, un archivo de texto con cabecera de versión (`SGA-TXT 1`) y un registro por línea: administrador, secciones, estudiantes, docentes, cargas académicas, evaluaciones y notas. Al abrir, el sistema valida la cabecera y avisa si el archivo está dañado o es de una versión distinta.

## Decisiones técnicas

- **Header-only**: cada módulo declara e implementa en su cabecera; se incluyen en `main.c` en orden de dependencia. Compila como una sola unidad de traducción, lo que permite funciones `static` sin exponer símbolos.
- **Cero dependencias externas**: solo la biblioteca estándar de C y la API de Windows (`windows.h`, `conio.h`).
- **Persistencia en texto plano** con separador `|` y validación de cabecera: fácil de inspeccionar, respaldar y migrar.
- **Datos en memoria**: la base se carga al arrancar y se reescribe completa al guardar, con control de errores en la apertura.

## Limitaciones conocidas

- Solo Windows: la interfaz depende de `windows.h` y `conio.h`.
- La contraseña se guarda con un hash djb2, suficiente para un trabajo académico pero **no criptográfico**; en producción debería usarse un algoritmo con sal.
- No hay pruebas automatizadas todavía; el build se verifica con GitHub Actions.

---

Proyecto final del primer año de **Ingeniería en Sistemas e Informática**.

Contacto: **aviladiego2810@gmail.com**
