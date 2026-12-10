#include "aoc.h"

#define TILE_ROBOT '@'
#define TILE_SHELTER 'S'
#define TILE_PATH '.'
#define TILE_CRYSTAL '#'

typedef struct Grid {
	size_t width, height, size;
	char* tiles;
	uint64_t* distances;
	size_t* floodQueue;
	size_t queueHead;
	size_t queueTail;
} Grid;

void GridFree(Grid* grid) {
	if (!grid) return;
	free(grid->tiles);
	free(grid->distances);
}

bool GridInitialize(Grid* grid, char** lines, size_t linesCount) {
	grid->width = strlen(*lines);
	grid->height = linesCount;
	grid->size = grid->width * grid->height;
	grid->tiles = calloc(grid->size + 1, sizeof(char));
	grid->distances = calloc(grid->size, sizeof(uint64_t));
	grid->floodQueue = calloc(grid->size, sizeof(size_t));

	if (!grid->tiles || !grid->distances) {
		free(grid->tiles);
		free(grid->distances);
		return false;
	}

	while (linesCount--) strcat(grid->tiles, *lines++);
	memset(grid->distances, -1, sizeof(uint64_t) * grid->size);

	return true;
}

Grid* ParseGrids(char** lines, size_t linesCount, size_t* sizeRef) {
	size_t gridsCount = 0;
	for (size_t i = 0; i < linesCount; i++) {
		size_t len = strlen(lines[i]);
		size_t blockCount = strspn(lines[i], "#");
		if (len && blockCount == len) gridsCount++;
	}
	gridsCount /= 2;

	Grid* grids = calloc(gridsCount, sizeof(Grid));
	if (!grids) return NULL;

	size_t idx = 0;

	for (size_t i = 0; i < linesCount; i++) {
		size_t len = strlen(lines[i]);
		size_t blockCount = strspn(lines[i], "#");
		if (!len || blockCount != len) continue;

		size_t gridStart = i;
		size_t gridEnd = i + 1;
		bool found = false;
		for (size_t j = i + 1; j < linesCount; j++) {
			len = strlen(lines[j]);
			blockCount = strspn(lines[j], "#");
			if (!len || blockCount != len) continue;
			found = true;
			gridEnd = j;
			i = j;
			break;
		}

		if (!found) continue;

		size_t gridLinesCount = (gridEnd - gridStart) + 1;
		bool success = GridInitialize(grids + idx, lines + gridStart, gridLinesCount);
		if (!success) {
			for (size_t j = 0; j < idx; j++) {
				GridFree(grids + j);
			}
			free(grids);
			return NULL;
		}
		idx++;
	}

	if (sizeRef) *sizeRef = gridsCount;
	return grids;
}

void GridQueuePush(Grid* grid, size_t value) { grid->floodQueue[grid->queueTail++] = value; }

size_t GridQueuePop(Grid* grid) { return grid->floodQueue[grid->queueHead++]; }

void GridTryFlood(Grid* grid, size_t x, size_t y, uint64_t newDist) {
	if (x >= grid->width || y >= grid->height) return;
	size_t idx = y * grid->width + x;

	uint64_t currDist = grid->distances[idx];
	if (currDist <= newDist) return;

	char tile = grid->tiles[idx];
	if (tile == TILE_CRYSTAL || tile == TILE_ROBOT) return;

	grid->distances[idx] = newDist;
	GridQueuePush(grid, idx);
}

void GridFillDistances(Grid* grid, size_t origin) {
	grid->queueHead = 0;
	grid->queueTail = 1;
	grid->floodQueue[0] = origin;
	grid->distances[origin] = 0;

	while (grid->queueHead < grid->queueTail) {
		size_t idx = GridQueuePop(grid);
		size_t x = idx % grid->width;
		size_t y = idx / grid->width;
		uint64_t newDist = grid->distances[idx] + 1;
		GridTryFlood(grid, x, y - 1, newDist);
		GridTryFlood(grid, x, y + 1, newDist);
		GridTryFlood(grid, x - 1, y, newDist);
		GridTryFlood(grid, x + 1, y, newDist);
	}
}

void GridExploreAllRobots(Grid* grid) {
	for (size_t i = 0; i < grid->size; i++) {
		if (grid->tiles[i] == TILE_ROBOT) GridFillDistances(grid, i);
	}
}

uint64_t GridGetTotalShelterDistanceCost(Grid* grid) {
	uint64_t total = 0;
	for (size_t i = 0; i < grid->size; i++) {
		if (grid->tiles[i] == TILE_SHELTER) total += grid->distances[i];
	}
	return total;
}

void PrintGrid(Grid* grid) {
	printf("w:%zu, h:%zu, s:%lu\n", grid->width, grid->height, GridGetTotalShelterDistanceCost(grid));
	for (size_t i = 0; i < grid->size; i += grid->width) {
		printf("%.*s\n", (int)grid->width, grid->tiles + i);
	}
	printf("\n");
}

int main(void) {
	size_t linesCount = 0;
	char** lines = GetFileLines("input.txt", &linesCount, true);
	if (!lines) exit(EXIT_FAILURE);

	size_t gridsCount = 0;
	Grid* grids = ParseGrids(lines, linesCount, &gridsCount);
	FreeLines(lines);
	if (!grids) exit(EXIT_FAILURE);

	uint64_t total = 1;
	for (size_t i = 0; i < gridsCount; i++) {
		GridExploreAllRobots(grids + i);
		total *= GridGetTotalShelterDistanceCost(grids + i);
		// PrintGrid(grids + i);
	}

	printf("total cost: %" PRIu64 "\n", total);

	for (size_t i = 0; i < gridsCount; i++) {
		GridFree(grids + i);
	}
	free(grids);
}
