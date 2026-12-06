#ifndef COLORES_H
#define COLORES_H

// Colores ANSI. Los colores de la marca se cargan en la paleta de la consola
// (ver paleta.h), asi que cada nombre se ve con el color de la marca:
// CIAN es el azul claro de acento, VERDE el de los avisos correctos y ROJO el de los errores
#define ROJO "\033[91m"
#define VERDE "\033[92m"
#define AMARILLO "\033[93m"
#define CIAN "\033[96m"
#define BLANCO "\033[97m"
#define GRIS "\033[90m"
#define BORDE "\033[94m"
#define NEGRITA "\033[1m"
#define RESET "\033[0m"
#define TITULO BLANCO

// Fondos de botones, campos y listas
#define FONDO_AZUL "\033[44m"
#define FONDO_TARJETA "\033[42m"

#endif
