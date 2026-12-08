#ifndef LOCATION_H
#define LOCATION_H

#include <regex.h>

#include "aoc.h"

typedef enum LocationType {
	LOC_ABSOLUTE,
	LOC_OFFSET,
	LOC_BETWEEN,
} LocationType;

typedef struct Vec2 {
	int64_t x, y;
} Vec2;

typedef struct Location {
	uint64_t id;
	LocationType type;
	Vec2 offset;
	uint64_t relA;
	uint64_t relB;

	Vec2 cachedPos;
	bool isCached;
} Location;

int CompareLocations(const Location* a, const Location* b);
Location* GetLocationByID(Location* locations, size_t len, uint64_t id);

Vec2 GetLocationPos(Location* locations, size_t len, size_t id);
uint64_t HashLocationID(const char* name, size_t len);
Location* ParseLocations(char** lines, size_t linesCount);

void PrintHash(uint64_t id);
void PrintVec2(Vec2 pos);
void PrintLocations(Location* locations, size_t len);

Location* CompletePart1(size_t* sizeRef);

#endif	// LOCATION_H