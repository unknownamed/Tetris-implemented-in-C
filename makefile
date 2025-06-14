CC := gcc

ifeq ($(OS),Windows_NT)
    PLATFORM := Windows
    EXE := .exe
    RM_CMD := del /q /f
    SHELL := cmd.exe
    .SHELLFLAGS := /c
    ifeq ($(shell where gcc 2>nul),)
        $(error "MinGW/MSYS2 GCC not found in PATH. Please install it or configure your PATH.")
    endif
else
    PLATFORM := Unix
    EXE :=
    RM_CMD := rm -f
    SHELL := /bin/bash
    .SHELLFLAGS := -ec
    ifeq ($(shell uname -s),Darwin)
        ifneq ($(wildcard /usr/local/bin/gcc-*),)
            CC := $(lastword $(sort $(wildcard /usr/local/bin/gcc-*)))
        else
            CC := clang
        endif
    endif
endif

TARGET := tetris$(EXE)
SRC := tetris.c
OBJ := $(SRC:.c=.o)

CFLAGS := -Wall -Wextra -Wno-unused-result -g -std=c11 -O2
LDFLAGS :=

.PHONY: all clean run

all: $(TARGET)
	@echo "--- Build successful: $(TARGET) ---"

$(TARGET): $(OBJ)
	@$(CC) $(OBJ) -o $(TARGET) $(LDFLAGS)

$(OBJ): $(SRC)
	@$(CC) $(CFLAGS) -c $(SRC) -o $(OBJ)

clean:
ifeq ($(PLATFORM),Windows)
	@if exist $(TARGET) $(RM_CMD) $(TARGET) >nul 2>nul || true
	@if exist $(OBJ) $(RM_CMD) $(OBJ) >nul 2>nul || true
else
	@$(RM_CMD) $(TARGET) $(OBJ)
endif
	@echo "--- Build files cleaned successfully ---"

run: all
ifeq ($(PLATFORM),Windows)
	@$(TARGET)
else
	@./$(TARGET)
endif