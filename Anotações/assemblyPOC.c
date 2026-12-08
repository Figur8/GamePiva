#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

int main(int argc, char *argv[]) {
	int init 0;
	for(int i = 0; i < argc; i++) {
		printf("%s\n", argv[i]);
		if(argv[i] == "--from") {
			printf("Value: %s\n", argv[i+1]);
		}
	}
	FILE *rom = fopen("Kirby's Dream Land (USA, Europe).gb", "rb");	
	uint8_t byte;
	int column_counter = 0;
	int memory_counter = 0;
	
	printf("%d: ", memory_counter);
	while(fread(&byte, sizeof(uint8_t), 1, rom) == 1) {
		printf("\33[48;5;%dm %02X \033[0m", byte, byte);
		column_counter++;
		memory_counter++;
		if(column_counter == 16) {
			printf("\n");
			printf("%d: ", memory_counter);
			column_counter = 0;
		}
	}
	fclose(rom);
}
