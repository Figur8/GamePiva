#include "memory.h"

void mem_write(Memory* mem, uint16_t address, uint8_t value){
	mem->data[address] = value;
}

uint8_t mem_read(Memory* mem, uint16_t address) {
	uint8_t value = mem->data[address];
	return value;
}
