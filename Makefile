# SGA - Sistema de Gestion Academica (Windows / MinGW-w64)
CC      ?= gcc
WINDRES ?= windres
CFLAGS  ?= -std=c11 -Wall -Wextra -O2
TARGET  := SGA.exe
RES     := recursos/icono.res

HEADERS := $(wildcard src/*/*.h)

.PHONY: all clean run

all: $(TARGET)

$(RES): recursos/icono.rc recursos/SGA.ico
	$(WINDRES) -I recursos recursos/icono.rc -O coff -o $(RES)

$(TARGET): main.c $(HEADERS) $(RES)
	$(CC) $(CFLAGS) main.c $(RES) -o $(TARGET) -static

run: $(TARGET)
	./$(TARGET)

clean:
	-rm -f $(RES) $(TARGET)
