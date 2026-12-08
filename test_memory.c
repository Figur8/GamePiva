#include <stdio.h>
#include <assert.h>
#include "memory.h"

void test_memory() {
	//TODO - Implementar modo de execução dos testes em random
	//TODO - Implementar diferenças entre os testes do TDD e do BDD, provavelmente implementar o processamento de gherkin cucumber no C
	//TODO - Produzir um ferramental para tornar esses testes menos repetitivos
	printf("Testing initializing memory, should have the correct length\n");
	//TODO - Essa inicialização tá técnica demais pra meu gosto.
	Memory mem = {0};
	int got = sizeof(mem);
	int expected = 65536;
	if (got == expected) {
		printf("	PASS\n");
	} else {
		printf("	FAIL\n");
	}

	printf("write in valid mid range address\n");
	//TODO - Preciso usar variáveis para os campos pois apenas lendo não dá pra saber a responsabilidade.
	Memory mem2 = {0};
	mem_write(&mem2, 0x01FF, 0x01);
	int got2 = mem2.data[0x01FF];
	int expected2 = 0x01;
	if (got2 == expected2) {
		printf("	PASS\n");
	} else {
		printf("	FAIL\n");
	}
	printf("write in minimum address valid\n");
	Memory mem3 = {0};
	mem_write(&mem3, 0x0000, 0x03);
	int got3 = mem3.data[0x0000];
	int expected3 = 0x03;
	if (got3 == expected3) {
		printf("	PASS\n");
	} else {
		printf("	FAIL\n");
	}
	printf("write in maximum address valid\n");
	Memory mem4 = {0};
	mem_write(&mem4, 0xFFFF, 0x07);
	int got4 = mem4.data[0xFFFF];
	int expected4 = 0x07;
	if(got4 == expected4) {
		printf("	PASS\n");
	} else {
		printf("	FAIL\n");
	}
	printf("write in invalid negative address number, should go to simetrical top of the stack\n");
	Memory mem5 = {0};
	mem_write(&mem5, -1, 0xAB);
	//TODO - Eu preciso explicar isso a nível de teste de forma melhor.
	int got5 = mem5.data[0xFFFF];
	//TODO - Talvez o mais interessante seria percorrer toda a memória até achar onde estava o valor e verificar se a posição era a esperada.
	int expected5 = 0xAB;
	if(got5 == expected5) {
		printf("	PASS\n");
	} else {
		printf("	FAIL\n");
	}
	printf("write in invalid positive address number, should go to simetrical bottom of the stack\n");
	Memory mem6 = {0};
	mem_write(&mem6, (0xFFFF + 0x0001), 0xFA);
	int got6 = mem6.data[0x0000];
	int expected6 = 0xFA;
	if(got6 == expected6) {
		printf("	PASS\n");
	} else {
		printf("	FAIL\n");
	}
	printf("Testing overwrite value in a address\n");
	Memory mem7 = {0};
	mem_write(&mem7, 0xFFFA, 0xAB);
	int got7 = mem7.data[0xFFFA];
	int expected7 = 0xAB;
	if(got7 == expected7) {
		mem_write(&mem7, 0xFFFA, 0xCD);
		int got8 = mem7.data[0xFFFA];
		int expected8 = 0xCD;
		if(got8 == expected8) {
			printf("	PASS\n");
		} else {
			printf("	FAIL\n");
		}
	} else {
		printf("	FAIL\n");
	}
	printf("Testing overwrite with same value in a address\n");
	Memory mem9 = {0};
	mem_write(&mem9, 0xFAFB, 0xDD);
	int got9 = mem9.data[0xFAFB];
	int expected9 = 0xDD;
	if(got9 == expected9) {
		mem_write(&mem9, 0XFAFB, 0xDD);
		int got10 = mem9.data[0xFAFB];
		int expected10 = 0xDD;
		if(got10 == expected10){
			printf("	PASS\n");
		} else {
			printf("	FAIL\n");
		}
	} else {
		printf("	FAIL\n");
	}
	printf("Read a valid mid range address\n"); 
	Memory mem11 = {0};
	mem_write(&mem11, 0xFBBB, 0xBA);
	int got11 = mem_read(&mem11, 0xFBBB);
	int expected11 = 0xBA;
	if(got11 == expected11) {
		printf("	PASS\n");
	} else {
		printf("	FAIL\n");
	}
	printf("Read at minimum valid address\n");
	Memory mem12 = {0};
	mem_write(&mem12, 0x0000, 0xCC);
	int got12 = mem_read(&mem12, 0x0000);
	int expected12 = 0xCC;
	if(got12 == expected12) {
		printf("	PASS\n");
	} else {
		printf("	FAIL\n");
	}
	printf("Read at maximum valid address\n");
	Memory mem13 = {0};
	mem_write(&mem13, 0xFFFF, 0xAF);
	int got13 = mem_read(&mem13, 0xFFFF);
	int expected13 = 0xAF;
	if(got13 == expected13) {
		printf("	PASS\n");
	} else {
		printf("	FAIL\n");
	}
	printf("Read a value in a same address twice\n");
	Memory mem14 = {0};
	mem_write(&mem14, 0xFDDD, 0xFE);
	int got14 = mem_read(&mem14, 0xFDDD);
	int expected14 = 0xFE;
	if(got14 == expected14){
		int got15 = mem_read(&mem14, 0xFDDD);
		if(got15 == expected14) {
			printf("	PASS\n");
		} else {
			printf("	FAIL\n");
		}
	} else {
		printf("	FAIL\n");
	}
	printf("Read a address and grants that it's not a other address value\n");	
	printf("Write a value in a address and grants that it not afect other address\n");
}

int main() {
	printf("MEMORY CENARIOS----------------------");
	printf("Init tests... \n");
	test_memory();
	printf("Finishh tests... \n");
	return 0;
}
