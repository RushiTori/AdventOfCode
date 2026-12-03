#include "aoc.h"

typedef struct TreePos {
	int x, y;
} TreePos;

typedef struct Forest {
	char** map;
	int width;
	int height;

	TreePos* trees;
	int treesCount;
} Forest;

#define TILE_TREE '#'
#define TILE_NONE '.'

char ForestGet(Forest forest, int x, int y) {
	if (x >= forest.width || y >= forest.height) return TILE_NONE;
	if (x < 0 || y < 0) return TILE_NONE;
	return forest.map[y][x];
}

bool ForestHasTreeAt(Forest forest, int x, int y) { return ForestGet(forest, x, y) == TILE_TREE; }

Forest ForestCreate(const char* path) {
	Forest forest = {0};

	size_t h = 0;
	forest.map = GetFileLines(path, &h, false);
	if (!forest.map) return (Forest){0};

	forest.width = strlen(forest.map[0]);
	forest.height = h;

	for (int y = 0; y < forest.height; y++) {
		for (int x = 0; x < forest.width; x++) {
			if (ForestHasTreeAt(forest, x, y)) forest.treesCount++;
		}
	}

	forest.trees = calloc(forest.treesCount, sizeof(TreePos));
	if (!forest.trees) {
		FreeLines(forest.map);
		return (Forest){0};
	}

	int idx = 0;
	for (int y = 0; y < forest.height; y++) {
		for (int x = 0; x < forest.width; x++) {
			if (ForestHasTreeAt(forest, x, y)) {
				forest.trees[idx++] = (TreePos){
					.x = x,
					.y = y,
				};
			}
		}
	}

	return forest;
}

void ForestFree(Forest forest) {
	FreeLines(forest.map);
	free(forest.trees);
}

uint64_t CountSquaresFrom(Forest forest, int x, int y) {
	int maxWidth = (forest.width - 1) - x;
	int maxHeight = (forest.height - 1) - y;

	int maxSize = (maxWidth < maxHeight) ? maxWidth : maxHeight;

	uint64_t count = 0;

	for (int i = 1; i <= maxSize; i++) {
		if (!ForestHasTreeAt(forest, x + i, y)) continue;
		if (!ForestHasTreeAt(forest, x, y + i)) continue;
		if (!ForestHasTreeAt(forest, x + i, y + i)) continue;
		count++;

		// printf("found square of size %zu at %zu, %zu\n", i + 1, x, y);
	}

	return count;
}

uint64_t GetRotatedSquareCount(Forest forest, TreePos a, TreePos b) {
	int diffX = b.x - a.x;
	int diffY = b.y - a.y;

	uint64_t count = 0;

	if (ForestHasTreeAt(forest, a.x - diffY, a.y + diffX) && ForestHasTreeAt(forest, b.x - diffY, b.y + diffX)) {
		count++;
	}

	return count;
}

uint64_t CountRotatedSquares(Forest forest) {
	uint64_t count = 0;

	for (int i = 0; i < forest.treesCount; i++) {
		for (int j = 0; j < forest.treesCount; j++) {
			if (i == j) continue;
			count += GetRotatedSquareCount(forest, forest.trees[i], forest.trees[j]);
		}
	}

	return count / 4;  // since we loop on every tree for every tree each unique squares is counted 4 times
}

void PrintLines(char** lines) {
	while (*lines) printf("%s\n", *lines++);
}

int main(void) {
	Forest forest = ForestCreate("input.txt");

	uint64_t squares = 0;

	for (int y = 0; y < forest.height; y++) {
		for (int x = 0; x < forest.width; x++) {
			if (ForestHasTreeAt(forest, x, y)) squares += CountSquaresFrom(forest, x, y);
		}
	}

	uint64_t rotatedCount = CountRotatedSquares(forest);

	printf("Squares: %" PRIu64 "\n", squares);
	printf("Rotated Squares: %" PRIu64 "\n", rotatedCount);

	ForestFree(forest);
}
