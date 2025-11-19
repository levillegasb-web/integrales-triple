# Makefile para proyecto de Propiedades Inerciales
# Universidad Nacional de Colombia - Calculo Vectorial

# Configuracion del compilador
CC = gcc
CFLAGS = -Wall -Wextra -pedantic -std=c99 -O2
LDFLAGS = -lm

# Rutas de directorios
DIR_SRC = src
DIR_INC = include
DIR_OBJ = obj

# Archivos del proyecto
FUENTES = $(DIR_SRC)/main.c $(DIR_SRC)/integracion.c $(DIR_SRC)/densidades.c
OBJETOS = $(DIR_OBJ)/main.o $(DIR_OBJ)/integracion.o $(DIR_OBJ)/densidades.o

# Ejecutable final
PROGRAMA = propiedades_inercia

# Objetivo principal
all: $(DIR_OBJ) $(PROGRAMA)

# Crear carpeta de objetos
$(DIR_OBJ):
	mkdir -p $(DIR_OBJ)

# Generar ejecutable
$(PROGRAMA): $(OBJETOS)
	$(CC) $(OBJETOS) -o $(PROGRAMA) $(LDFLAGS)

# Compilar main.c
$(DIR_OBJ)/main.o: $(DIR_SRC)/main.c $(DIR_INC)/densidades.h $(DIR_INC)/integracion.h
	$(CC) $(CFLAGS) -c $(DIR_SRC)/main.c -o $(DIR_OBJ)/main.o

# Compilar integracion.c
$(DIR_OBJ)/integracion.o: $(DIR_SRC)/integracion.c $(DIR_INC)/integracion.h $(DIR_INC)/densidades.h
	$(CC) $(CFLAGS) -c $(DIR_SRC)/integracion.c -o $(DIR_OBJ)/integracion.o

# Compilar densidades.c
$(DIR_OBJ)/densidades.o: $(DIR_SRC)/densidades.c $(DIR_INC)/densidades.h
	$(CC) $(CFLAGS) -c $(DIR_SRC)/densidades.c -o $(DIR_OBJ)/densidades.o

# Eliminar archivos generados
clean:
	rm -rf $(DIR_OBJ) $(PROGRAMA) resultados.csv

# Eliminar solo objetos
limpiar-obj:
	rm -rf $(DIR_OBJ)

# Compilar y ejecutar
ejecutar: $(PROGRAMA)
	./$(PROGRAMA)

# Mostrar opciones
ayuda:
	@echo "Comandos disponibles:"
	@echo "  make          - Compilar proyecto"
	@echo "  make clean    - Borrar archivos generados"
	@echo "  make ejecutar - Compilar y correr"
	@echo "  make ayuda    - Ver este mensaje"

.PHONY: all clean limpiar-obj ejecutar ayuda
