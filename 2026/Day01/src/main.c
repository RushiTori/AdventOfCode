#include "aoc.h"

typedef struct Thing {
	uint64_t num;
	uint64_t count;
} Thing;

int32_t ThingCompare(const Thing* a, const Thing* b) {
	if (a->count < b->count) return -1;
	if (a->count > b->count) return 1;
	return 0;
}

size_t GetThingsCount(char** lines, size_t linesCount) {
	size_t thingsCount = 0;
	for (size_t i = 0; i < linesCount; i++) {
		size_t j = i;
		do {
			i++;
		} while (i < linesCount && strcmp(lines[i], lines[j]) == 0);
		i--;
		thingsCount++;
	}

	return thingsCount;
}

Thing* ParseThings(char** lines, size_t linesCount, size_t* sizeRef) {
	size_t size = GetThingsCount(lines, linesCount);
	Thing* things = calloc(size, sizeof(Thing));
	if (!things) return NULL;

	size_t idx = 0;
	for (size_t i = 0; i < linesCount; i++) {
		size_t j = i;
		do {
			i++;
		} while (i < linesCount && !strcmp(lines[i], lines[j]));
		things[idx++] = (Thing){
			.count = i - j,
			.num = atoi(lines[j]),
		};
		i--;
	}

	if (sizeRef) *sizeRef = size;
	return things;
}

int StringCompare(const void* a, const void* b) {
	const char* strA = *(const char**)a;
	const char* strB = *(const char**)b;

	return strcmp(strA, strB);
}

void PrintLines(char** lines) {
	while (*lines) printf("%s\n", *lines++);
}

void PrintThings(Thing* things, size_t thingsCount) {
	for (size_t i = 0; i < thingsCount; i++) {
		printf("%" PRIu64 ": %" PRIu64 "\n", things[i].num, things[i].count);
	}
}

int main(void) {
	size_t linesCount = 0;
	char** lines = GetFileLines("input.txt", &linesCount, false);
	if (!lines) exit(EXIT_FAILURE);

	qsort(lines, linesCount, sizeof(char*), (__compar_fn_t)StringCompare);

	size_t thingsCount = 0;
	Thing* things = ParseThings(lines, linesCount, &thingsCount);
	if (!things) {
		FreeLines(lines);
		exit(EXIT_FAILURE);
	}

	qsort(things, thingsCount, sizeof(Thing), (__compar_fn_t)ThingCompare);

	uint64_t first = things[thingsCount - 1].num;
	uint64_t second = things[thingsCount - 2].num;
	uint64_t third = things[thingsCount - 3].num;
	printf("Most often: %" PRIu64 "\n", first * second * third);

	first = things[0].num;
	second = things[1].num;
	third = things[2].num;
	printf("Least often: %" PRIu64 "\n", first * second * third);

	FreeLines(lines);
	free(things);
}
