# Compiler and flags
CC = gcc
CFLAGS = -g -Wall -Iinclude

# Directories
SRC_DIR = src
OBJ_DIR = obj
TARGET = simulador

# Find all .c files in subdirectories
SOURCES := $(shell find $(SRC_DIR) -name "*.c")
# Generate object file paths
OBJECTS := $(SOURCES:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)

# Default target
all: $(TARGET)

# Link the executable
$(TARGET): $(OBJECTS)
	$(CC) $(OBJECTS) -o $(TARGET)

# Rule to compile source files to objects
# This ensures subdirectories are created inside obj/ as needed
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) -c $< -o $@

# Clean up
clean:
	rm -rf $(OBJ_DIR) $(TARGET)

.PHONY: all clean