#pragma once
#include <stdint.h>
#include "registers.h"
#include "memory.h"

void stack_push(uint16_t* stack_pointer, 
		Memory* mem, 
		uint16_t couple_value);

typedef void (*PairSetter)(Registers* reg, uint8_t high_byte, uint8_t low_byte);

void stack_pop(uint16_t* stack_pointer, 
		Registers* reg, 
		Memory* mem, 
		PairSetter set_pair);

uint8_t fetch(Memory* mem, Registers* reg);
