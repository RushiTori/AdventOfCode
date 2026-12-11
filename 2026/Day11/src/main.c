#include <regex.h>

#include "aoc.h"

#define INST_PATTERN "acc = (acc|(-?[0-9]+)) ([+-]) (acc|(-?[0-9]+))( if acc ([<>]) (-?[0-9]+))?"

#define IDX_WHOLE 0
#define IDX_ARG_A_WHOLE 1
#define IDX_ARG_A_VALUE 2
#define IDX_OPERATOR 3
#define IDX_ARG_B_WHOLE 4
#define IDX_ARG_B_VALUE 5
#define IDX_CONDITION_WHOLE 6
#define IDX_CONDITION_OP 7
#define IDX_CONDITION_VALUE 8

#define OP_ADD '+'
#define OP_SUB '-'
#define COND_NONE 0
#define COND_LT '<'
#define COND_GT '>'

typedef struct Instruction {
	bool opOrderReversed;
	char operator;
	int64_t arg;

	char cond;
	int64_t condValue;
} Instruction;

Instruction* ParseInstructions(char** lines, size_t linesCount) {
	Instruction* instructions = calloc(linesCount, sizeof(Instruction));
	if (!instructions) return NULL;

	regex_t reg;
	int error = regcomp(&reg, INST_PATTERN, REG_EXTENDED);
	if (error) {
		free(instructions);
		return NULL;
	}
	regmatch_t matches[16];

#define IsMatchValid(id) (matches[(id)].rm_so != -1)
#define MatchParse(id) strtoll(lines[i] + matches[(id)].rm_so, NULL, 10)
#define MatchGetChar(id, n) lines[i][matches[(id)].rm_so + (n)]

	for (size_t i = 0; i < linesCount; i++) {
		error = regexec(&reg, lines[i], 16, matches, 0);
		if (error == REG_NOMATCH) continue;
		if (IsMatchValid(IDX_ARG_A_VALUE)) {
			instructions[i].arg = MatchParse(IDX_ARG_A_VALUE);
			instructions[i].opOrderReversed = true;
		}
		if (IsMatchValid(IDX_ARG_B_VALUE)) instructions[i].arg = MatchParse(IDX_ARG_B_VALUE);
		if (IsMatchValid(IDX_OPERATOR)) instructions[i].operator = MatchGetChar(IDX_OPERATOR, 0);

		if (IsMatchValid(IDX_CONDITION_OP)) instructions[i].cond = MatchGetChar(IDX_CONDITION_OP, 0);
		if (IsMatchValid(IDX_CONDITION_VALUE)) instructions[i].condValue = MatchParse(IDX_CONDITION_VALUE);
	}

	regfree(&reg);

	return instructions;
}

int64_t RunInstructions(const Instruction* instructions, size_t instCount, int64_t acc) {
	for (size_t i = 0; i < instCount; i++) {
		const Instruction* inst = instructions + i;
		bool canApply = true;

		if (inst->cond == COND_LT) canApply = acc < inst->condValue;
		if (inst->cond == COND_GT) canApply = acc > inst->condValue;

		if (!canApply) continue;

		if (inst->operator == OP_ADD) {
			acc = (inst->opOrderReversed) ? (inst->arg + acc) : (acc + inst->arg);
		}
		if (inst->operator == OP_SUB) {
			acc = (inst->opOrderReversed) ? (inst->arg - acc) : (acc - inst->arg);
		}
	}

	return acc;
}

void PrintLines(char** lines) {
	while (*lines) printf("%s\n", *lines++);
}

int main(void) {
	size_t count = 0;
	char** lines = GetFileLines("input.txt", &count, false);
	if (!lines) exit(EXIT_FAILURE);

	Instruction* instructions = ParseInstructions(lines, count);
	FreeLines(lines);
	if (!instructions) exit(EXIT_FAILURE);

	int64_t id2026 = RunInstructions(instructions, count, 2026);
	printf("ID for 2026: %ld\n", id2026);

	free(instructions);
}
