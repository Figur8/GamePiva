CC ?= cc
CFLAGS ?= -std=c11 -Wall -Wextra -g

TARGET = gbemulator

# Livro: todo .md da pasta livro/, em ordem de nome (01_, 02_, ...)
BOOK_DIR = livro
BOOK_SRCS = $(sort $(wildcard $(BOOK_DIR)/*.md))
BOOK_PDF = livro.pdf
BOOK_BREAK = .quebra_de_pagina.md

# Todo arquivo test_*.c vira um teste.
TEST_SRCS = $(wildcard test_*.c)
TESTS = $(TEST_SRCS:.c=)

# Módulos do emulador: todo .c que não é o main nem um teste
MODULES = $(filter-out main.c $(TEST_SRCS),$(wildcard *.c))
HEADERS = $(wildcard *.h)

.PHONY: all build test run clean help pdf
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
	rm -f $(TARGET) $(TESTS) $(BOOK_PDF) $(BOOK_BREAK)

help:
	@echo "Uso: make <alvo>"
	@echo ""
	@echo "  make build        compila o emulador ($(TARGET))"
	@echo "  make run          compila e roda o emulador"
	@echo "  make test         compila e roda todos os test_*.c; falha se algum falhar"
	@echo "  make test_sm83    compila só esse teste (rode com ./test_sm83)"
	@echo "  make pdf          junta os .md de $(BOOK_DIR)/ em $(BOOK_PDF) (precisa de pandoc e xelatex)"
	@echo "  make clean        apaga o executável e os testes compilados"
	@echo "  make help         mostra esta ajuda"
	@echo ""
	@echo "Testes encontrados: $(TESTS)"
	@echo "Capítulos do livro: $(BOOK_SRCS)"

# Livro em PDF. Entre um capítulo e outro entra um arquivo com \newpage,
# para cada capítulo começar numa página nova.
pdf: $(BOOK_PDF)

$(BOOK_PDF): $(BOOK_SRCS)
	@printf '\n\\newpage\n' > $(BOOK_BREAK)
	pandoc $(foreach f,$(BOOK_SRCS),$(f) $(BOOK_BREAK)) \
		--from markdown --pdf-engine=xelatex --toc --toc-depth=2 \
		--metadata title="Do bit ao Kirby" --metadata lang=pt-BR \
		-V geometry:margin=2.5cm -V fontsize=11pt \
		-V mainfont="DejaVu Serif" -V monofont="DejaVu Sans Mono" \
		-V monofontoptions=Scale=0.8 \
		-o $@
	@rm -f $(BOOK_BREAK)
