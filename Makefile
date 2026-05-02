# Hybrid Inventory Manager - Makefile
# C files compile as C, C++ files compile as C++, linked into one executable

CXX      = g++
CC       = gcc

CFLAGS   = -Wall -Wextra -std=c11   -Iinclude
CXXFLAGS = -Wall -Wextra -std=c++17 -Iinclude

TARGET   = inventory_manager
BUILDDIR = build

# Source files
C_SRCS   = src/inventory.c
CXX_SRCS = src/InventoryManager.cpp src/main.cpp

# Object files
C_OBJS   = $(patsubst src/%.c,   $(BUILDDIR)/%.o, $(C_SRCS))
CXX_OBJS = $(patsubst src/%.cpp, $(BUILDDIR)/%.o, $(CXX_SRCS))

ALL_OBJS = $(C_OBJS) $(CXX_OBJS)

# Default target
all: $(BUILDDIR) $(TARGET)

$(BUILDDIR):
	mkdir -p $(BUILDDIR)

# Link with g++ (needed for C++ standard library)
$(TARGET): $(ALL_OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^
	@echo "Build successful → ./$(TARGET)"

# Compile C sources
$(BUILDDIR)/%.o: src/%.c
	$(CC) $(CFLAGS) -c $< -o $@

# Compile C++ sources
$(BUILDDIR)/%.o: src/%.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -rf $(BUILDDIR) $(TARGET) inventory.dat

.PHONY: all clean
