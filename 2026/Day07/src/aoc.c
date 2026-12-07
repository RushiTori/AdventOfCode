
#include "aoc.h"

char* GetFileData(const char* path, size_t* sizeRef) {
	FILE* file = fopen(path, "r");
	if (!file) return NULL;

	fseek(file, 0, SEEK_END);
	int64_t len = ftell(file);
	fseek(file, 0, SEEK_SET);

	char* buffer = calloc(len + 1, sizeof(char));
	if (!buffer) {
		fclose(file);
		return NULL;
	}

	fread(buffer, len, sizeof(char), file);
	fclose(file);

	if (sizeRef) *sizeRef = len;

	return buffer;
}

static size_t GetLineCount(const char* str, bool getEmptyLines) {
	size_t lineCount = getEmptyLines;

	while (*str) {
		size_t lineLen = strcspn(str, "\n");
		str += lineLen;
		if (lineLen && !getEmptyLines) lineCount++;

		size_t nlCount = strspn(str, "\n");
		str += nlCount;
		if (getEmptyLines) lineCount += nlCount;
	}

	return lineCount;
}

char** GetFileLines(const char* path, size_t* sizeRef, bool getEmptyLines) {
	size_t rawLen = 0;
	char* raw = GetFileData(path, &rawLen);
	if (!raw) return NULL;

	size_t lineCount = GetLineCount(raw, getEmptyLines);
	char** lines = calloc(lineCount + 1, sizeof(char*));
	if (!lines) {
		free(raw);
		return NULL;
	}

	size_t index = 0;  // index of current line
	char* ptr = raw;
	do {
		size_t lineLen = strcspn(ptr, "\n");
		if (lineLen) {
			lines[index] = strndup(ptr, lineLen);
			if (!lines[index]) goto failed_line;
			index++;
			ptr += lineLen;
		}

		size_t nlCount = strspn(ptr, "\n");
		if (getEmptyLines && nlCount) {
			size_t emptyCount = nlCount;
			if (lineLen) emptyCount--;
			for (size_t i = 0; i < emptyCount; i++) {
				lines[index] = strdup("");
				if (!lines[index]) goto failed_line;
				index++;
			}
		}
		ptr += nlCount;

		bool getLastEmptyLine = getEmptyLines && !*ptr && nlCount;
		bool getOnlyEmptyLine = getEmptyLines && !*ptr && !lineLen && !nlCount;
		if (getLastEmptyLine || getOnlyEmptyLine) {
			lines[index] = strdup("");
			if (!lines[index]) goto failed_line;
		}
	} while (*ptr);

	free(raw);
	if (sizeRef) *sizeRef = lineCount;
	return lines;

failed_line:
	for (size_t i = 0; i < index; i++) {
		free(lines[i]);
	}
	free(lines);
	free(raw);
	return NULL;
}

void FreeLines(char** lines) {
	char** ptr = lines;
	while (*ptr) free(*ptr++);
	free(lines);
}