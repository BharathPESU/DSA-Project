# Makefile for Sensor Data Logger Project

# Compiler settings
CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -O2
TARGET = sensor_logger

# Source files
SOURCES = sensor.c main.c
OBJECTS = $(SOURCES:.c=.o)
HEADERS = sensor.h

# Default target
all: $(TARGET)

# Build executable
$(TARGET): $(OBJECTS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJECTS)
	@echo "✓ Build successful! Run with: ./$(TARGET)"

# Compile source files
%.o: %.c $(HEADERS)
	$(CC) $(CFLAGS) -c $< -o $@

# Clean build files
clean:
	rm -f $(OBJECTS) $(TARGET)
	@echo "✓ Cleaned build files"

# Run the program
run: $(TARGET)
	./$(TARGET)

# Run automated test
test: $(TARGET)
	@echo "Running automated test..."
	./test_demo.sh

# Check for memory leaks (requires valgrind)
memcheck: $(TARGET)
	valgrind --leak-check=full --show-leak-kinds=all ./$(TARGET)

# Display help
help:
	@echo "Available targets:"
	@echo "  make          - Build the project"
	@echo "  make clean    - Remove build files"
	@echo "  make run      - Build and run the program"
	@echo "  make test     - Run automated tests"
	@echo "  make memcheck - Check for memory leaks (requires valgrind)"
	@echo "  make help     - Display this help"

.PHONY: all clean run test memcheck help
