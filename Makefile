CC ?= cc
CFLAGS ?= -std=c11 -Wall -Wextra -g

TARGET = gbemulator

# Todo arquivo test_*.c vira um teste.
TEST_SRCS = $(wildcard test_*.c)
TESTS = $(TEST_SRCS:.c=)

# Módulos do emulador: todo .c que não é o main nem um teste
MODULES = $(filter-out main.c $(TEST_SRCS),$(wildcard *.c))
HEADERS = $(wildcard *.h)

.PHONY: all build test run clean help
.SUFFIXES:

all: help

build: $(TARGET)

$(TARGET): main.c $(MODULES) $(HEADERS)
	$(CC) $(CFLAGS) -o $@ main.c $(MODULES)

# Cada teste é compilado junto com todos os módulos
test_%: test_%.c $(MODULES) $(HEADERS)
	$(CC) $(CFLAGS) -o $@ $< $(MODULES)

# Roda todos os testes e falha se algum falhar
test: $(TESTS)
	@status=0; \
	for t in $(TESTS); do \
		echo "== $$t"; \
		./$$t || status=1; \
	done; \
	exit $$status

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET) $(TESTS)

help:
	@echo "Uso: make <alvo>"
	@echo ""
	@echo "  make build        compila o emulador ($(TARGET))"
	@echo "  make run          compila e roda o emulador"
	@echo "  make test         compila e roda todos os test_*.c; falha se algum falhar"
	@echo "  make test_sm83    compila só esse teste (rode com ./test_sm83)"
	@echo "  make clean        apaga o executável e os testes compilados"
	@echo "  make help         mostra esta ajuda"
	@echo ""
	@echo "Testes encontrados: $(TESTS)"
