#pragma once
#include <stdint.h>
#include "registers.h"
#include "memory.h"

void stack_push(uint16_t* stack_pointer, 
		Memory* mem, 
		uint16_t couple_value);
