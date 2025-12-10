# ML-DSL Compiler Makefile
# Multi-pass optimizing compiler for ML pipelines

# Compiler and flags
CC = gcc
CFLAGS = -Wall -Wextra -g -O2
LDFLAGS = -lfl

# Target executable
TARGET = mldsl_compiler

# Source files
LEXER_SRC = ml_dsl.l
PARSER_SRC = ml_dsl.y
SEMANTIC_SRC = semantic.c
CODEGEN_SRC = codegen.c

# Generated files
LEXER_OUT = lex.yy.c
PARSER_OUT = ml_dsl.tab.c
PARSER_HEADER = ml_dsl.tab.h

# Object files
LEXER_OBJ = lex.yy.o
PARSER_OBJ = ml_dsl.tab.o
SEMANTIC_OBJ = semantic.o
CODEGEN_OBJ = codegen.o

# All object files
OBJECTS = $(LEXER_OBJ) $(PARSER_OBJ) $(SEMANTIC_OBJ) $(CODEGEN_OBJ)

# Default target
all: $(TARGET)
	@echo ""
	@echo "✓ Build successful!"
	@echo "  Run with: ./$(TARGET) <input.mldsl>"
	@echo ""

# Link all object files to create executable
$(TARGET): $(OBJECTS)
	@echo "Linking..."
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJECTS) $(LDFLAGS)

# Generate parser from Bison specification
$(PARSER_OUT) $(PARSER_HEADER): $(PARSER_SRC)
	@echo "Running Bison (Parser Generator)..."
	bison -d -v $(PARSER_SRC)

# Generate lexer from Flex specification
$(LEXER_OUT): $(LEXER_SRC) $(PARSER_HEADER)
	@echo "Running Flex (Lexer Generator)..."
	flex $(LEXER_SRC)

# Compile lexer
$(LEXER_OBJ): $(LEXER_OUT) ml_dsl.h
	$(CC) $(CFLAGS) -c $(LEXER_OUT) -o $(LEXER_OBJ)

# Compile parser
$(PARSER_OBJ): $(PARSER_OUT) ml_dsl.h
	$(CC) $(CFLAGS) -c $(PARSER_OUT) -o $(PARSER_OBJ)

# Compile semantic analyzer
$(SEMANTIC_OBJ): $(SEMANTIC_SRC) ml_dsl.h
	$(CC) $(CFLAGS) -c $(SEMANTIC_SRC) -o $(SEMANTIC_OBJ)

# Compile code generator
$(CODEGEN_OBJ): $(CODEGEN_SRC) ml_dsl.h
	$(CC) $(CFLAGS) -c $(CODEGEN_SRC) -o $(CODEGEN_OBJ)

# Clean build artifacts
clean:
	@echo "Cleaning build files..."
	rm -f $(OBJECTS)
	rm -f $(LEXER_OUT)
	rm -f $(PARSER_OUT) $(PARSER_HEADER)
	rm -f ml_dsl.output
	rm -f $(TARGET)
	rm -f output.py
	rm -f Dockerfile requirements.txt
	rm -f *.png
	rm -f *.pkl
	rm -f model_metadata.json
	@echo "✓ Clean complete"

# Clean everything including backups
distclean: clean
	rm -f *~
	rm -f *.backup
	rm -f core

# Install (optional)
install: $(TARGET)
	@echo "Installing $(TARGET) to /usr/local/bin..."
	sudo cp $(TARGET) /usr/local/bin/
	@echo "✓ Installation complete"

# Uninstall (optional)
uninstall:
	@echo "Removing $(TARGET) from /usr/local/bin..."
	sudo rm -f /usr/local/bin/$(TARGET)
	@echo "✓ Uninstall complete"

# Run tests (you can add test files later)
test: $(TARGET)
	@echo "Running tests..."
	@if [ -f example1.mldsl ]; then \
		./$(TARGET) example1.mldsl; \
	else \
		echo "No test files found"; \
	fi

# Show help
help:
	@echo "ML-DSL Compiler Makefile"
	@echo ""
	@echo "Available targets:"
	@echo "  all        - Build the compiler (default)"
	@echo "  clean      - Remove build artifacts"
	@echo "  distclean  - Remove all generated files"
	@echo "  test       - Run test examples"
	@echo "  install    - Install to /usr/local/bin"
	@echo "  uninstall  - Remove from /usr/local/bin"
	@echo "  help       - Show this help message"
	@echo ""
	@echo "Usage:"
	@echo "  make              # Build compiler"
	@echo "  make clean        # Clean build"
	@echo "  make test         # Run tests"
	@echo ""

# Phony targets
.PHONY: all clean distclean install uninstall test help

# Dependency tracking
$(LEXER_OBJ): ml_dsl.h $(PARSER_HEADER)
$(PARSER_OBJ): ml_dsl.h
$(SEMANTIC_OBJ): ml_dsl.h
$(CODEGEN_OBJ): ml_dsl.h