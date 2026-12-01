#include "aoc.h"

void PrintLines(char** lines) {
	while (*lines) printf("%s\n", *lines++);
}

int main(void) {
	size_t linesCount = 0;
	char** lines = GetFileLines("input.txt", &linesCount, false);
	if (!lines) exit(EXIT_FAILURE);

	// WIP
	PrintLines(lines);

	FreeLines(lines);
}
