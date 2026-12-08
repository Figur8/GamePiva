#include <stdio.h>

void colorfulText(char* text, int red, int green, int blue) {
	printf("\33[43;2;%d;%d;%dm %s \33[0m\n", red, green, blue, text);
}

int main() {
	colorfulText("textão", 48, 5, 17);
	colorfulText("teste 2", 48, 5, 67);
	return 0;
}
