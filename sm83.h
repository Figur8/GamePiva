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

//TODO Falta criar um ENUM para os tipos de operandos

typedef enum {
	OP_PARAM_NONE,
	OP_PARAM_A,
	OP_PARAM_B,
	OP_PARAM_C,
	OP_PARAM_D,
	OP_PARAM_E,
	OP_PARAM_H,
	OP_PARAM_L,
	OP_PARAM_BC,
	OP_PARAM_DE,
	OP_PARAM_HL,
	OP_PARAM_SP,
	OP_PARAM_PC,
	OP_PARAM_N8,
	OP_PARAM_N16,
	OP_PARAM_A8,
	OP_PARAM_A16,
	OP_PARAM_E8,
} OpParam;

typedef struct {
	int operation;
	OpParam destiny;
	OpParam source;
	uint8_t operandBytesAmount;
	uint8_t data[2];
} Instruction;

Instruction decode(uint8_t byte_found);
