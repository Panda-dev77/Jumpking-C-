# --- PROJECT CONFIGURATION ---
TARGET = jumpking.exe
BUILD_DIR = bin
OBJ_DIR = obj

# --- PROJECT CONFIGURATION ---
TARGET = jumpking.exe
BUILD_DIR = bin
OBJ_DIR = obj
SRC_DIR = src

# List of all source files, now pointing to the 'src' directory
SRCS = $(wildcard $(SRC_DIR)/*.cpp)
# Automatically create object file list (e.g., obj/main.o, obj/Player.o)
OBJS = $(patsubst $(SRC_DIR)/%.cpp, $(OBJ_DIR)/%.o, $(SRCS))

# --- COMPILER CONFIGURATION ---
# Using g++ (GNU C++ compiler) for MSYS2 Mingw environment
CC = g++
CPPFLAGS = -std=c++17 -Wall -Wextra -Wpedantic

# --- SFML CONFIGURATION ---
# Base path for Mingw64 (adjust if you installed SFML differently)
SFML_ROOT = C:/msys64/mingw64

# Compiler include search path for SFML headers
SFML_INCLUDE = -I$(SFML_ROOT)/include
# Linker search path for SFML libraries
SFML_LIB_PATH = -L$(SFML_ROOT)/lib

# List of all required SFML modules (Crucial: -lsfml-audio added)
SFML_LIBS = -lsfml-graphics -lsfml-window -lsfml-system -lsfml-audio

# Combined flags for compilation and linking
# -mconsole keeps the terminal open for debugging (e.g., std::cout output)
LDFLAGS = $(SFML_LIB_PATH) $(SFML_LIBS) -mconsole


# --- BUILD TARGETS ---

# Default target: builds the executable
all: directories $(BUILD_DIR)/$(TARGET)

# Rule to link object files into the final executable
$(BUILD_DIR)/$(TARGET): $(OBJS)
	@echo "Linking executable: $@"
	$(CC) $(OBJS) -o $@ $(LDFLAGS)

# New Rule to compile C++ source files from the src directory
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp
	@echo "Compiling $<"
	# The -Iinclude flag is crucial here since your headers are in 'include/'
	$(CC) $(CPPFLAGS) $(SFML_INCLUDE) -Iinclude -c $< -o $@

# --- DEPENDENCY MANAGEMENT (Optimized for .h changes) ---

# Object files depend on their respective header files
$(OBJ_DIR)/main.o: $(SRC_DIR)/main.cpp include/Player.h include/Coin.h include/Level.h
$(OBJ_DIR)/Player.o: $(SRC_DIR)/Player.cpp include/Player.h include/Coin.h
$(OBJ_DIR)/Coin.o: $(SRC_DIR)/Coin.cpp include/Coin.h
$(OBJ_DIR)/Level.o: $(SRC_DIR)/Level.cpp include/Level.h include/Coin.h

# --- UTILITIES ---

# Create necessary directories (bin and obj)
directories:
	@mkdir -p $(BUILD_DIR) $(OBJ_DIR)

# Clean target: removes object files and the executable
clean:
	@echo "Cleaning up build files..."
	@rm -rf $(OBJ_DIR)
	@rm -f $(BUILD_DIR)/$(TARGET)

# Phony targets are commands that are not actual files
.PHONY: all clean directories