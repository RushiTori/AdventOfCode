#include "aoc.h"

bool DoTheyAllFit(const char* code, size_t codeLen, size_t mod, size_t reminder) {
	char curr = '?';
	for (size_t i = reminder; i < codeLen; i += mod) {
		char col = code[i];
		if (col == '?') continue;
		if (curr == '?') curr = col;
		if (col != curr) return false;
	}
	return true;
}

size_t GetMinSeqLen(const char* code) {
	size_t len = strlen(code);

	for (size_t i = 1; i < len; i++) {
		bool allFit = true;
		for (size_t j = 0; j < i; j++) {
			if (DoTheyAllFit(code, len, i, j)) continue;
			allFit = false;
			break;
		}

		if (allFit) return i;
	}

	return len;
}

size_t GetSumOfMinSeq(char** lines) {
	size_t count = 0;
	while (*lines) count += GetMinSeqLen(*lines++);
	return count;
}

char* JoinLines(char** lines) {
	size_t len = 0;
	char** ptr = lines;
	while (*ptr) len += strlen(*ptr++);

	char* buffer = calloc(len + 1, sizeof(char));
	if (!buffer) return NULL;

	ptr = lines;
	while (*ptr) strcat(buffer, *ptr++);

	return buffer;
}

void PrintLines(char** lines) {
	while (*lines) printf("%s\n", *lines++);
}

int main(void) {
	size_t linesCount = 0;
	char** lines = GetFileLines("input.txt", &linesCount, false);
	if (!lines) exit(EXIT_FAILURE);

	size_t sum = GetSumOfMinSeq(lines);
	printf("Sum: %zu\n", sum);

	char* joined = JoinLines(lines);
	if (!joined) {
		FreeLines(lines);
		exit(EXIT_FAILURE);
	}

	size_t bigSeq = GetMinSeqLen(joined);
	printf("Big Sequence: %zu\n", bigSeq);

	FreeLines(lines);
	free(joined);
}
