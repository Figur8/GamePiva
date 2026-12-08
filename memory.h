#pragma once
#include <stdint.h>
#define MEMORY_SIZE 0x10000

typedef struct {
	uint8_t data[MEMORY_SIZE];
} Memory;

void mem_write(Memory* mem, uint16_t address, uint8_t value);
uint8_t mem_read(Memory* mem, uint16_t address);
