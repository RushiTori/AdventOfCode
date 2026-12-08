#include <math.h>

#include "aoc.h"

#define TriangleN(n) (((n) * ((n) + 1)) / 2)

int64_t ReduceTriangularStage(int64_t curr, int64_t max) {
	if (curr <= max) return curr;
	curr -= max;
	int64_t stage = (int64_t)((sqrtl(8.0L * curr + 1.0L) - 1.0L) / 2.0L);
	if (TriangleN(stage) < curr) stage++;
	int64_t triangle = TriangleN(stage);
	triangle -= stage - 1;
	return (stage * 2 - 1) + (triangle - curr);
}

void PrintStringTriangulated(const char* str, int64_t offset, int64_t subLen) {
	int64_t seedLen = strlen(str);
	printf("Starting at %lu: ", offset);
	for (int64_t i = 0; i < subLen; i++) {
		int64_t idx = offset + i;
		while (idx > seedLen) idx = ReduceTriangularStage(idx, seedLen);
		printf("%c", str[idx - 1]);
	}
	printf("\n");
}

int main(void) {
	size_t linesCount = 0;
	char** lines = GetFileLines("input.txt", &linesCount, false);
	if (!lines) exit(EXIT_FAILURE);

	const char* seed = strrchr(lines[0], ' ') + 1;
	int passIdx = atoi(strrchr(lines[1], ' '));
	int passLen = atoi(strrchr(lines[2], ' '));

	PrintStringTriangulated(seed, passIdx, passLen);
	PrintStringTriangulated(seed, passIdx + 100000000000000, passLen);

	FreeLines(lines);
}