#include <regex.h>

#include "aoc.h"

typedef enum ButtonInstID {
	INST_BACK = 0,
	INST_OCTAL,
	INST_APPEND,
	INST_MUL,
	INST_DIV,
	INST_CHANGE,
} ButtonInstID;

#define EXPR_INST_BACK "(bksp)"
#define EXPR_INST_OCTAL "(oct)"
#define EXPR_INST_APPEND "([0-9])"
#define EXPR_INST_MUL "(\\*[0-9])"
#define EXPR_INST_DIV "(/[0-9])"
#define EXPR_INST_CHANGE "([0-9]->[0-9])"

#define EXPR_INST_ALL \
	"\\[(" EXPR_INST_BACK "|" EXPR_INST_OCTAL "|" EXPR_INST_APPEND "|" EXPR_INST_MUL "|" EXPR_INST_DIV "|" EXPR_INST_CHANGE ")\\]"

#define MATCH_IDX_INST_BACK 2
#define MATCH_IDX_INST_OCTAL 3
#define MATCH_IDX_INST_APPEND 4
#define MATCH_IDX_INST_MUL 5
#define MATCH_IDX_INST_DIV 6
#define MATCH_IDX_INST_CHANGE 7

#define IsMatchValid(match) ((match).rm_so != -1)

typedef struct ButtonInst {
	ButtonInstID id;
	uint64_t a;
	uint64_t b;
} ButtonInst;

size_t GetInstCount(const char* code) {
	size_t count = 0;
	while ((code = strchr(code, '['))) {
		count++;
		code++;
	}
	return count;
}

ButtonInst* ParseInstructions(const char* code, size_t* sizeRef) {
	size_t count = GetInstCount(code);
	if (!count) return NULL;

	ButtonInst* inst = calloc(count, sizeof(ButtonInst));
	if (!inst) return NULL;

	regmatch_t matches[8] = {0};
	regex_t reg = (regex_t){0};

	int res = regcomp(&reg, EXPR_INST_ALL, REG_EXTENDED);
	if (res) {
		free(inst);
		return NULL;
	}

	size_t idx = 0;
	while (!regexec(&reg, code, 8, matches, 0)) {
		if (IsMatchValid(matches[MATCH_IDX_INST_BACK])) {
			inst[idx].id = INST_BACK;
		} else if (IsMatchValid(matches[MATCH_IDX_INST_OCTAL])) {
			inst[idx].id = INST_OCTAL;
		} else if (IsMatchValid(matches[MATCH_IDX_INST_APPEND])) {
			inst[idx].id = INST_APPEND;
			char numChar = code[matches[MATCH_IDX_INST_APPEND].rm_so];
			inst[idx].a = numChar - '0';
			inst[idx].b = inst[idx].a;
		} else if (IsMatchValid(matches[MATCH_IDX_INST_MUL])) {
			inst[idx].id = INST_MUL;
			char numChar = code[matches[MATCH_IDX_INST_MUL].rm_so + 1];
			inst[idx].a = numChar - '0';
			inst[idx].b = inst[idx].a;
		} else if (IsMatchValid(matches[MATCH_IDX_INST_DIV])) {
			inst[idx].id = INST_DIV;
			char numChar = code[matches[MATCH_IDX_INST_DIV].rm_so + 1];
			inst[idx].a = numChar - '0';
			inst[idx].b = inst[idx].a;
		} else if (IsMatchValid(matches[MATCH_IDX_INST_CHANGE])) {
			inst[idx].id = INST_CHANGE;
			char numCharA = code[matches[MATCH_IDX_INST_CHANGE].rm_so];
			inst[idx].a = numCharA - '0';
			char numCharB = code[matches[MATCH_IDX_INST_CHANGE].rm_eo - 1];
			inst[idx].b = numCharB - '0';
		}
		idx++;
		code += matches[0].rm_eo;
	}

	regfree(&reg);

	if (sizeRef) *sizeRef = count;
	return inst;
}

uint64_t ButtonInstApply(ButtonInst inst, uint64_t curr, bool shouldLimit) {
	char buffer[64] = {0};
	uint64_t result = curr;

	switch (inst.id) {
		case INST_BACK: result /= 10; break;

		case INST_OCTAL:
			snprintf(buffer, 64, "%lo", result);
			sscanf(buffer, "%lu", &result);
			break;

		case INST_APPEND: result = result * 10 + inst.a; break;
		case INST_MUL: result *= inst.a; break;
		case INST_DIV: result /= inst.a; break;

		case INST_CHANGE: {
			snprintf(buffer, 64, "%lu", result);
			char* ptr = buffer;
			while (*ptr) {
				if ((uint64_t)(*ptr - '0') == inst.a) *ptr = inst.b + '0';
				ptr++;
			}
			sscanf(buffer, "%lu", &result);
		} break;
	}

	if (shouldLimit && result >= 10000) result = curr;
	return result;
}

uint64_t Interpret(const ButtonInst* inst, size_t instCount) {
	uint64_t result = 0;

	for (size_t i = 0; i < instCount; i++) {
		result = ButtonInstApply(inst[i], result, false);
	}

	return result;
}

uint64_t GetSumOfComboUpTo3(const ButtonInst* inst, size_t instCount) {
	size_t resultsCount = instCount + (instCount * instCount) + (instCount * instCount * instCount);
	uint64_t* results = calloc(resultsCount, sizeof(uint64_t));
	if (!results) return -1;

	ButtonInst combo[3] = {0};
	size_t idx = 0;

	for (size_t i = 0; i < instCount; i++) {
		combo[0] = inst[i];
		results[idx++] = Interpret(combo, 1);
	}

	for (size_t i = 0; i < instCount; i++) {
		combo[0] = inst[i];
		for (size_t j = 0; j < instCount; j++) {
			combo[1] = inst[j];
			results[idx++] = Interpret(combo, 2);
		}
	}

	for (size_t i = 0; i < instCount; i++) {
		combo[0] = inst[i];
		for (size_t j = 0; j < instCount; j++) {
			combo[1] = inst[j];
			for (size_t k = 0; k < instCount; k++) {
				combo[2] = inst[k];
				results[idx++] = Interpret(combo, 3);
			}
		}
	}

	uint64_t sum = 0;

	for (size_t i = 0; i < resultsCount; i++) {
		bool unique = true;
		for (size_t j = 0; j < i; j++) {
			if (results[i] != results[j]) continue;
			unique = false;
			break;
		}
		if (unique) sum += results[i];
	}

	free(results);
	return sum;
}

void floodfill(const int* graph, size_t width, bool* filled, uint64_t origin) {
	if (filled[origin]) return;
	filled[origin] = true;

	for (size_t i = 0; i < width; i++) {
		floodfill(graph, width, filled, graph[origin * width + i]);
	}
}

uint64_t GetSumOfAllCombo(const ButtonInst* inst, size_t instCount) {
	int map[10000 * instCount];

	for (size_t i = 0; i < 10000; i++) {
		for (size_t j = 0; j < instCount; j++) {
			map[i * instCount + j] = ButtonInstApply(inst[j], i, true);
		}
	}
	bool reachable[10000] = {0};

	floodfill(map, instCount, reachable, 0);

	uint64_t sum = 0;
	for (size_t i = 0; i < 10000; i++) {
		if (reachable[i]) sum += i;
	}
	return sum;
}

int main(void) {
	char* data = GetFileData("input.txt", NULL);
	if (!data) exit(EXIT_FAILURE);

	size_t instCount = 0;
	ButtonInst* inst = ParseInstructions(data, &instCount);
	free(data);
	if (!inst) exit(EXIT_FAILURE);

	uint64_t sum3 = GetSumOfComboUpTo3(inst, instCount);
	printf("Sum (up to 3): %lu\n", sum3);

	uint64_t sumAll = GetSumOfAllCombo(inst, instCount);
	printf("Sum (total): %lu\n", sumAll);

	free(inst);
}
