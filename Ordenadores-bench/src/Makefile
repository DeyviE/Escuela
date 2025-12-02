# =====================
# Makefile mejorado
# Proyecto: Ordenadores-bench
# =====================

# Compilador y flags
CC      = gcc
CFLAGS  = -Wall -O2

# Carpetas
SRC_DIR     = .
SORTS_DIR   = sorts
OBJ_DIR     = obj

# Ejecutable final
TARGET = bench

# Archivos fuente principales
SRCS = \
	$(SRC_DIR)/main.c \
	$(SRC_DIR)/generators.c \
	$(SRC_DIR)/io.c \
	$(SRC_DIR)/metrics.c \
	$(SRC_DIR)/utils.c

# Archivos fuente de algoritmos de ordenamiento
SRCS_SORT = \
	$(SORTS_DIR)/on2.c \
	$(SORTS_DIR)/quickSort.c \
	$(SORTS_DIR)/linear.c \
	$(SORTS_DIR)/hybrid.c \
	$(SORTS_DIR)/helpers.c

# Objetos generados
OBJS = $(SRCS:%.c=$(OBJ_DIR)/%.o) $(SRCS_SORT:%.c=$(OBJ_DIR)/%.o)

# ===== Reglas =====

all: $(TARGET)
	@echo ">> Compilación completa"

# Enlazado final
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^ -lm

# Regla genérica para compilar .c -> .o
# Crea automáticamente la carpeta necesaria dentro de obj/
$(OBJ_DIR)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

# Ejecutar benchmark
run: all
	./$(TARGET)

# Limpieza de archivos objeto
clean:
	rm -rf $(OBJ_DIR)

# Limpieza total
cleanall: clean
	rm -f $(TARGET)

.PHONY: all clean cleanall run
