#include "sm83.h"
#include <stdint.h>
#include "memory.h"

//TODO - FAZER O stack_push e devolver o valor correto direto
void stack_push(uint16_t* stack_pointer, 
		Memory* mem,
		uint16_t couple_value) {
	mem->data[*stack_pointer - 1] = (uint8_t)(couple_value >> 8);
		mem->data[*stack_pointer - 2] = (uint8_t)couple_value;
	*stack_pointer = *stack_pointer - 2;
}

void stack_pop(uint16_t* stack_pointer, 
		Registers* reg,
		Memory* mem,
		PairSetter set_pair) {
	uint8_t low = mem->data[*stack_pointer];
	uint8_t high = mem->data[*stack_pointer + 1];
	*stack_pointer = *stack_pointer + 2;
	set_pair(reg, high, low);
};

uint8_t fetch(Memory* mem, Registers* reg) {
	uint8_t value = mem->data[reg->PC];
	reg->PC = reg->PC + 1;
		
	return value;
};

Instruction decode(uint8_t byte_found){
	Instruction decoded_instruction;
	switch (byte_found) {
		case 0xC3:
			decoded_instruction = (Instruction){
				.operation		= 0xC3,
				.destiny		= OP_PARAM_PC,
				.source			= OP_PARAM_A16,
				.operandBytesAmount	= 2
			};
			break;
		default:
			decoded_instruction = (Instruction){
				.operation	= 0x00,
			};
			break;
	}
	return decoded_instruction; 
};
