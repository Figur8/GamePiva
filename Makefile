CC ?= cc
CFLAGS ?= -std=c11 -Wall -Wextra -g

TARGET = gbemulator

# Todo arquivo test_*.c vira um teste.
TEST_SRCS = $(wildcard test_*.c)
TESTS = $(TEST_SRCS:.c=)

# Módulos do emulador: todo .c que não é o main nem um teste
MODULES = $(filter-out main.c $(TEST_SRCS),$(wildcard *.c))
HEADERS = $(wildcard *.h)

.PHONY: all build test run clean
.SUFFIXES:

all: build

build: $(TARGET)

$(TARGET): main.c
	$(CC) $(CFLAGS) -o $@ main.c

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
