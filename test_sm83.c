#include <stdio.h>
#include "sm83.h"
#include "memory.h"
#include "registers.h"

void test_stack_pointer_operations() {
	printf("Push a couple register\n");
	Memory mem = {0};
	Registers reg = {
		.PC = 0x0000,
		.SP = 0xFFFE,
		.A = 0xAF,
		.B = 0x00,
		.C = 0x00,
		.D = 0x00,
		.E = 0x00,
		.F = 0xD0,
		.H = 0x00,
		.L = 0x00,
	};
	uint16_t couple_register_value = get_af_register(&reg);
	stack_push(&reg.SP, &mem, couple_register_value);
	int got = reg.SP;
	int expected = 0xFFFC;
	if(got == expected) { 
		printf("	PASS\n");
	} else {
		printf("	FAIL\n");
	}
	//TODO - Na real isso era pra tá dentro do if de sucesso da primeira validação
	int got2 = mem.data[reg.SP];
	int got3 = mem.data[reg.SP + 1];
	if((got2 == reg.F) & (got3 == reg.A)) {
		printf("	PASS\n");
	} else {
		printf("	FAIL\n");
		printf("expected: %x, got: %x \n", reg.F, got2);
	}
	printf("Push more than a couple of registers\n");
	Memory mem2 = {0};
	Registers reg2 = {
		.PC = 0x0000,
		.SP = 0xFFFE, 
		.A = 0xDE,
		.B = 0xEF,
		.C = 0x23,
		.D = 0x00,
		.E = 0x00,
		.F = 0xF0,
		.H = 0x00,
		.L = 0x00,
	};
	uint16_t couple_register_value2 = get_af_register(&reg2);
	stack_push(&reg2.SP, &mem2, couple_register_value2);
	int got4 = reg2.SP;
	int expected2 = 0xFFFC;
	if(got4 == expected2) {
		printf("	PASS\n");
	} else {
		printf("	FAIL\n");
	}
	uint16_t couple_register_value3 = get_bc_register(&reg2);
	stack_push(&reg2.SP, &mem2, couple_register_value3);
	int got5 = reg2.SP;
	int expected3 = 0xFFFA;
	if(got5 == expected3) {
		printf("	PASS\n");
	} else {
		printf("	FAIL\n");
	}
	int got6 = mem2.data[reg2.SP];
	int got7 = mem2.data[reg2.SP + 1];
	int got8 = mem2.data[reg2.SP + 2];
	int got9 = mem2.data[reg2.SP + 3];
	if(got6 == reg2.C) {
		printf("	PASS\n");
	} else {
		printf("	FAIL\n");
	}
	if(got7 == reg2.B) { 
		printf("	PASS\n");
	} else {
		printf("	FAIL\n");
	}
	if(got8 == reg2.F) {
		printf("	PASS\n");
	} else {
		printf("	FAIL\n");
	}
	if(got9 == reg2.A) {
		printf("	PASS\n");
	} else {
		printf("	FAIL\n");
	}
	printf("POP a couple register\n");
	Memory mem3 = {0};
	Registers reg3 = {
		.PC = 0x0000,
		.SP = 0xFFFE,
		.A = 0x11,
		.B = 0x33,
		.C = 0x44,
		.D = 0x00,
		.E = 0x00,
		.F = 0x22,
		.H = 0x00,
		.L = 0x00
	};
	stack_push(&reg3.SP, &mem3, get_af_register(&reg3));
	stack_push(&reg3.SP, &mem3, get_bc_register(&reg3));
	stack_pop(&reg3.SP, &reg3, &mem3, set_de_register);
	int got10 = 0xFFFC;
	if(got10 == reg3.SP){
		printf("	PASS\n");
	} else {
		printf("	FAIL\n");
	}
	//TODO - Precisamos fazer a implementação nos registradores sobre o registrador F sempre ficar zerado ao fazer o set
	
}

int main(void) {
	test_stack_pointer_operations();
	return 0;
}
