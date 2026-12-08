#include <stdint.h>
#include <stdio.h>

int main() {
	uint8_t b = 0xAA;
	uint8_t c = 0x1B;
	uint16_t d = ((uint16_t)b) << 8;
	d = d | c;
	printf("0x%04X \n", d);
	return 0;
}
