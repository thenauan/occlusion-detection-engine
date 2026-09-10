# Makefile para o TP1 de Estruturas de Dados
# Compilador C++
CXX = g++

# Flags de compilacao (utilizando C++11, conforme especificado)
CXXFLAGS = -std=c++11 -Wall -Iinclude

# Diretorios
SRC_DIR = src
OBJ_DIR = obj
BIN_DIR = bin
INCLUDE_DIR = include

# Arquivos fonte
SOURCES = $(wildcard $(SRC_DIR)/*.cpp)

# Arquivos objeto (correspondentes aos fontes)
OBJECTS = $(patsubst $(SRC_DIR)/%.cpp, $(OBJ_DIR)/%.o, $(SOURCES))

# Nome do executavel
EXECUTABLE = $(BIN_DIR)/tp1.out

# Regra principal: compila tudo
all: $(EXECUTABLE)

# Regra para criar o executavel
$(EXECUTABLE): $(OBJECTS)
	@mkdir -p $(BIN_DIR)
	$(CXX) $(CXXFLAGS) -o $@ $^

# Regra para compilar os arquivos objeto
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp
	@mkdir -p $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Regra para limpar os arquivos gerados
clean:
	rm -rf $(OBJ_DIR) $(BIN_DIR)

# Evita conflitos com arquivos chamados 'all' ou 'clean'
.PHONY: all clean