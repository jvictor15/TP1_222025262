# ============================================================
#  Makefile – Sistema de Gerenciamento Scrum (TP1)
#  Compilação: GNU Make + GCC/G++ (MinGW no Windows)
#
#  Uso:
#    make          → compila target 'app' (Release)
#    make debug    → compila com símbolos de depuração
#    make testes   → compila e executa testes unitários
#    make docs     → gera documentação Doxygen
#    make clean    → remove binários e objetos gerados
#    make all      → app + testes + docs
# ============================================================

# ── Configurações ────────────────────────────────────────────
CXX      := g++
CXXFLAGS := -std=c++14 -Wall -Wextra
SRCDIR   := src
BINDIR   := bin
OBJDIR   := obj

# Fontes do sistema principal (sem testes)
APP_SRCS := $(SRCDIR)/dominios.cpp \
            $(SRCDIR)/entidades.cpp \
            $(SRCDIR)/servicos.cpp  \
            $(SRCDIR)/apresentacao.cpp \
            $(SRCDIR)/main.cpp

# Fontes dos testes unitários (sem servicos/apresentacao/main)
TST_SRCS := $(SRCDIR)/dominios.cpp \
            $(SRCDIR)/entidades.cpp \
            $(SRCDIR)/testes.cpp

APP_OUT  := $(BINDIR)/Release/app.exe
DBG_OUT  := $(BINDIR)/Debug/app.exe
TST_OUT  := $(BINDIR)/Testes/testes.exe

# ── Targets ──────────────────────────────────────────────────

.PHONY: all app debug testes docs clean

## Default: build release
all: app testes docs

## Sistema principal (Release)
app:
	@echo "[BUILD] Compilando sistema principal (Release)..."
	@if not exist "$(BINDIR)\Release" mkdir "$(BINDIR)\Release"
	$(CXX) $(CXXFLAGS) -O2 -o $(APP_OUT) $(APP_SRCS)
	@echo "[OK]    $(APP_OUT) gerado."

## Sistema principal (Debug)
debug:
	@echo "[BUILD] Compilando sistema principal (Debug)..."
	@if not exist "$(BINDIR)\Debug" mkdir "$(BINDIR)\Debug"
	$(CXX) $(CXXFLAGS) -g -o $(DBG_OUT) $(APP_SRCS)
	@echo "[OK]    $(DBG_OUT) gerado."

## Testes unitários
testes:
	@echo "[BUILD] Compilando testes unitários..."
	@if not exist "$(BINDIR)\Testes" mkdir "$(BINDIR)\Testes"
	$(CXX) $(CXXFLAGS) -g -o $(TST_OUT) $(TST_SRCS)
	@echo "[RUN]   Executando testes..."
	@$(TST_OUT)

## Doxygen
docs:
	@echo "[DOCS]  Gerando documentação Doxygen..."
	@if not exist "..\docs\doxygen" mkdir "..\docs\doxygen"
	doxygen ..\configs\Doxyfile
	@echo "[OK]    Documentação gerada em docs/doxygen/html/"

## Limpeza
clean:
	@echo "[CLEAN] Removendo artefatos de build..."
	@if exist "$(BINDIR)\Release" rmdir /s /q "$(BINDIR)\Release"
	@if exist "$(BINDIR)\Debug"   rmdir /s /q "$(BINDIR)\Debug"
	@if exist "$(BINDIR)\Testes"  rmdir /s /q "$(BINDIR)\Testes"
	@if exist "$(OBJDIR)"         rmdir /s /q "$(OBJDIR)"
	@echo "[OK]    Limpeza concluída."
