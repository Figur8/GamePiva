#include <stdio.h> 
#include <time.h>
#include <stdint.h>
#include <stdlib.h>
#include "registers.h"

void power_up_sequence(Registers* reg) {
	*reg = (Registers){
		.SP = 0xFFFE,
		.PC = 0x0100,
		.A = 0x01,
		.B = 0x00,
		.C = 0x13,
		.D = 0x00,
		.E = 0xD8,
		.F = 0xB0,
		.H = 0x01,
		.L = 0x4D
	};
}

int system_clock_count = 0;

static inline void cycle(float seconds) {
	float milli_seconds = CLOCKS_PER_SEC * seconds;

	clock_t start_time = clock();
	while(clock() < start_time + milli_seconds);
	system_clock_count++;
	printf("Master clock | Passou %f segundos\n", seconds);
	printf("Count system clock: %d\n", (system_clock_count));
	if(system_clock_count == 4) {
		printf("System clock | 1/4 do master clock\n");
		system_clock_count = 0;
	}
}

int main(){
	Registers reg;
	power_up_sequence(&reg);
	// PREPARE FOR CLOCK
	float master_clock_frequency = ((float)1/4.194304 * 1000000.0f) / 1000000.0f;;
	while(1) {
		cycle(master_clock_frequency);
	}
	return 0;
}
