#include "aoc.h"

typedef enum TileType {
	TILE_OBSTACLE = 0,	// '#'
	TILE_ANY,			// '.'
	TILE_VERTICAL,		// '|'
	TILE_HORIZONTAL,	// '-'
	TILE_UP_LEFT,		// 'F'
	TILE_UP_RIGHT,		// '7'
	TILE_DOWN_LEFT,		// 'L'
	TILE_DOWN_RIGHT,	// 'J'
	TILE_TYPE_COUNT,
} TileType;

uint64_t TileTypeGetPrice(TileType type) {
	if (type == TILE_VERTICAL) return 2;
	if (type == TILE_HORIZONTAL) return 3;
	if (type == TILE_UP_LEFT) return 5;
	if (type == TILE_UP_RIGHT) return 7;
	if (type == TILE_DOWN_LEFT) return 11;
	if (type == TILE_DOWN_RIGHT) return 13;
	return 0;
}

bool TileTypeCanConnectUp(TileType type) {
	if (type == TILE_ANY) return true;
	if (type == TILE_VERTICAL) return true;
	if (type == TILE_DOWN_LEFT) return true;
	if (type == TILE_DOWN_RIGHT) return true;
	return false;
}

bool TileTypeCanConnectRight(TileType type) {
	if (type == TILE_ANY) return true;
	if (type == TILE_HORIZONTAL) return true;
	if (type == TILE_UP_LEFT) return true;
	if (type == TILE_DOWN_LEFT) return true;
	return false;
}

bool TileTypeCanConnectDown(TileType type) {
	if (type == TILE_ANY) return true;
	if (type == TILE_VERTICAL) return true;
	if (type == TILE_UP_LEFT) return true;
	if (type == TILE_UP_RIGHT) return true;
	return false;
}

bool TileTypeCanConnectLeft(TileType type) {
	if (type == TILE_ANY) return true;
	if (type == TILE_HORIZONTAL) return true;
	if (type == TILE_UP_RIGHT) return true;
	if (type == TILE_DOWN_RIGHT) return true;
	return false;
}

TileType GetTileType(char c) {
	if (c == '#') return TILE_OBSTACLE;
	if (c == '.') return TILE_ANY;
	if (c == '|') return TILE_VERTICAL;
	if (c == '-') return TILE_HORIZONTAL;
	if (c == 'F') return TILE_UP_LEFT;
	if (c == '7') return TILE_UP_RIGHT;
	if (c == 'L') return TILE_DOWN_LEFT;
	if (c == 'J') return TILE_DOWN_RIGHT;
	return TILE_OBSTACLE;
}

typedef struct Tile {
	TileType type;
	bool canConnectUp;
	bool canConnectRight;
	bool canConnectDown;
	bool canConnectLeft;
	size_t x, y;
} Tile;

uint64_t TileGetPositionFactor(const Tile* tile) {
	if (!tile) return 0;
	return 1 + tile->x * 1000 + tile->y;
}

bool TileCanCollapse(const Tile* tile) {
	if (!tile) return false;
	if (tile->type != TILE_ANY) return false;
	size_t count = 0;
	if (tile->canConnectUp) count++;
	if (tile->canConnectRight) count++;
	if (tile->canConnectDown) count++;
	if (tile->canConnectLeft) count++;
	return (count == 2);
}

typedef struct Grid {
	size_t width, height;
	Tile* tiles;
} Grid;

Tile* GridGetTile(Grid* grid, size_t x, size_t y) {
	if (x >= grid->width || y >= grid->height) return NULL;
	size_t idx = y * grid->width + x;
	return grid->tiles + idx;
}

Tile* GridGetTileUp(Grid* grid, Tile* tile) {
	if (!tile) return NULL;
	return GridGetTile(grid, tile->x, tile->y - 1);
}

Tile* GridGetTileRight(Grid* grid, Tile* tile) {
	if (!tile) return NULL;
	return GridGetTile(grid, tile->x, tile->y + 1);
}

Tile* GridGetTileDown(Grid* grid, Tile* tile) {
	if (!tile) return NULL;
	return GridGetTile(grid, tile->x - 1, tile->y);
}

Tile* GridGetTileLeft(Grid* grid, Tile* tile) {
	if (!tile) return NULL;
	return GridGetTile(grid, tile->x + 1, tile->y);
}

void TileFindPossibleConnections(Tile* tile, Grid* grid) {
	if (!tile) return;

	tile->canConnectUp = false;
	tile->canConnectRight = false;
	tile->canConnectDown = false;
	tile->canConnectLeft = false;

	if (tile->type != TILE_ANY) return;

	Tile* up = GridGetTileUp(grid, tile);
	Tile* down = GridGetTileRight(grid, tile);
	Tile* left = GridGetTileDown(grid, tile);
	Tile* right = GridGetTileLeft(grid, tile);

	if (up && TileTypeCanConnectDown(up->type)) tile->canConnectUp = true;
	if (right && TileTypeCanConnectLeft(right->type)) tile->canConnectRight = true;
	if (down && TileTypeCanConnectUp(down->type)) tile->canConnectDown = true;
	if (left && TileTypeCanConnectRight(left->type)) tile->canConnectLeft = true;
}

bool TileTryCollapse(Tile* tile, Grid* grid) {
	if (!tile) return false;
	if (tile->type != TILE_ANY) return false;
	TileFindPossibleConnections(tile, grid);
	// if (!TileCanCollapse(tile)) return false;

	bool collapsed = false;

	Tile* up = GridGetTileUp(grid, tile);
	Tile* down = GridGetTileRight(grid, tile);
	Tile* left = GridGetTileDown(grid, tile);
	Tile* right = GridGetTileLeft(grid, tile);

	size_t connectionsCount = 0;
	if (tile->canConnectUp) connectionsCount++;
	if (tile->canConnectRight) connectionsCount++;
	if (tile->canConnectDown) connectionsCount++;
	if (tile->canConnectLeft) connectionsCount++;

	if (connectionsCount == 2) {
		if (tile->canConnectUp && tile->canConnectDown) tile->type = TILE_VERTICAL;
		if (tile->canConnectLeft && tile->canConnectRight) tile->type = TILE_HORIZONTAL;
		if (tile->canConnectUp && tile->canConnectLeft) tile->type = TILE_DOWN_RIGHT;
		if (tile->canConnectUp && tile->canConnectRight) tile->type = TILE_DOWN_LEFT;
		if (tile->canConnectDown && tile->canConnectLeft) tile->type = TILE_UP_RIGHT;
		if (tile->canConnectDown && tile->canConnectRight) tile->type = TILE_UP_LEFT;
		collapsed = true;
	} else {
		bool isStrongUp = (up && up->type != TILE_ANY && tile->canConnectUp);
		bool isStrongRight = (right && right->type != TILE_ANY && tile->canConnectRight);
		bool isStrongDown = (down && down->type != TILE_ANY && tile->canConnectDown);
		bool isStrongLeft = (left && left->type != TILE_ANY && tile->canConnectLeft);

		connectionsCount = 0;
		if (isStrongUp) connectionsCount++;
		if (isStrongRight) connectionsCount++;
		if (isStrongDown) connectionsCount++;
		if (isStrongLeft) connectionsCount++;

		if (connectionsCount == 2) {
			if (isStrongUp && isStrongDown) tile->type = TILE_VERTICAL;
			if (isStrongLeft && isStrongRight) tile->type = TILE_HORIZONTAL;
			if (isStrongUp && isStrongLeft) tile->type = TILE_DOWN_RIGHT;
			if (isStrongUp && isStrongRight) tile->type = TILE_DOWN_LEFT;
			if (isStrongDown && isStrongLeft) tile->type = TILE_UP_RIGHT;
			if (isStrongDown && isStrongRight) tile->type = TILE_UP_LEFT;
			collapsed = true;
		}
	}

	if (collapsed) {
		TileTryCollapse(GridGetTileUp(grid, tile), grid);
		TileTryCollapse(GridGetTileRight(grid, tile), grid);
		TileTryCollapse(GridGetTileDown(grid, tile), grid);
		TileTryCollapse(GridGetTileLeft(grid, tile), grid);
	}

	return collapsed;
}

Grid* GridParse(char** lines, size_t linesCount) {
	Grid* grid = calloc(1, sizeof(Grid));
	if (!grid) return NULL;

	grid->height = linesCount;
	grid->width = strlen(*lines);

	size_t tilesCount = grid->width * grid->height;
	grid->tiles = calloc(tilesCount, sizeof(Tile));
	if (!grid->tiles) {
		free(grid);
		return NULL;
	}

	for (size_t y = 0; y < grid->height; y++) {
		char* line = lines[y];
		for (size_t x = 0; x < grid->width; x++) {
			size_t idx = y * grid->width + x;
			Tile* tile = grid->tiles + idx;

			tile->x = x;
			tile->y = y;
			tile->type = GetTileType(line[x]);
		}
	}

	for (size_t i = 0; i < tilesCount; i++) {
		TileFindPossibleConnections(grid->tiles + i, grid);
	}

	return grid;
}

void GridFree(Grid* grid) {
	free(grid->tiles);
	free(grid);
}

void TileTypePrint(TileType type) {
	if (type == TILE_OBSTACLE) putchar('#');
	if (type == TILE_ANY) putchar('.');
	if (type == TILE_VERTICAL) putchar('|');
	if (type == TILE_HORIZONTAL) putchar('-');
	if (type == TILE_UP_LEFT) putchar('F');
	if (type == TILE_UP_RIGHT) putchar('7');
	if (type == TILE_DOWN_LEFT) putchar('L');
	if (type == TILE_DOWN_RIGHT) putchar('J');
}

void GridPrint(Grid* grid) {
	size_t tilesCount = grid->width * grid->height;
	for (size_t i = 0; i < tilesCount; i++) {
		if (i % grid->width == 0) putchar('\n');
		TileTypePrint(grid->tiles[i].type);
	}
	putchar('\n');
}

int main(void) {
	size_t linesCount = 0;
	char** lines = GetFileLines("input.txt", &linesCount, false);
	if (!lines) exit(EXIT_FAILURE);

	Grid* grid = GridParse(lines, linesCount);
	FreeLines(lines);

	bool canCollapse = true;
	while (canCollapse) {
		canCollapse = false;

		size_t tilesCount = grid->width * grid->height;
		for (size_t i = 0; i < tilesCount; i++) {
			Tile* tile = grid->tiles + i;
			if (TileTryCollapse(tile, grid)) canCollapse = true;
		}
	}
	// GridPrint(grid);

	uint64_t totalPrice = 0;
	size_t tilesCount = grid->width * grid->height;
	for (size_t i = 0; i < tilesCount; i++) {
		Tile* tile = grid->tiles + i;
		totalPrice += TileTypeGetPrice(tile->type) * TileGetPositionFactor(tile);
	}
	printf("Total Price (partial): %" PRIu64 "\n", totalPrice);

	GridFree(grid);
}
