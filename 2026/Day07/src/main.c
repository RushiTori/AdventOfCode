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

#define Vec2Add(a, b) \
	(Vec2) { .x = (a).x + (b).x, .y = (a).y + (b).y }

#define Vec2Div(a, n) \
	(Vec2) { .x = (a).x / (n), .y = (a).y / (n) }

typedef struct Location {
	uint64_t id;
	LocationType type;
	Vec2 offset;
	uint64_t relA;
	uint64_t relB;

	Vec2 cachedPos;
	bool isCached;
} Location;

#define EXPR_LOC_ABSOLUTE "at ([0-9]+),([0-9]+)"
#define EXPR_LOC_OFFSET "([+-][0-9]+),([+-][0-9]+) from ([A-Z]+)"
#define EXPR_LOC_BETWEEN "between ([A-Z]+) and ([A-Z]+)"
#define EXPR_LOCATION_ALL "([A-Z]+) is ((" EXPR_LOC_ABSOLUTE ")|(" EXPR_LOC_OFFSET ")|(" EXPR_LOC_BETWEEN "))"

#define IDX_LOC_ID 1

#define IDX_LOC_ABSOLUTE 3
#define IDX_LOC_ABSOLUTE_X 4
#define IDX_LOC_ABSOLUTE_Y 5

#define IDX_LOC_OFFSET 6
#define IDX_LOC_OFFSET_X 7
#define IDX_LOC_OFFSET_Y 8
#define IDX_LOC_OFFSET_O 9

#define IDX_LOC_BETWEEN 10
#define IDX_LOC_BETWEEN_A 11
#define IDX_LOC_BETWEEN_B 12

int CompareLocations(const Location* a, const Location* b) {
	if (a->id < b->id) return -1;
	if (a->id > b->id) return 1;
	return 0;
}

Location* GetLocationByID(Location* locations, size_t len, uint64_t id) {
	Location toFind = (Location){.id = id};
	return bsearch(&toFind, locations, len, sizeof(Location), (__compar_fn_t)CompareLocations);
}

Vec2 GetLocationPos(Location* locations, size_t len, size_t id) {
	Location* loc = GetLocationByID(locations, len, id);
	if (!loc) return (Vec2){.x = INT64_MAX, .y = INT64_MAX};
	if (loc->isCached) return loc->cachedPos;

	Vec2 pos = (Vec2){0};

	if (loc->type == LOC_ABSOLUTE) pos = loc->offset;
	if (loc->type == LOC_OFFSET) pos = Vec2Add(GetLocationPos(locations, len, loc->relA), loc->offset);
	if (loc->type == LOC_BETWEEN)
		pos = Vec2Div(Vec2Add(GetLocationPos(locations, len, loc->relA), GetLocationPos(locations, len, loc->relB)), 2);

	loc->cachedPos = pos;
	loc->isCached = true;

	return pos;
}

uint64_t HashLocationID(const char* name, size_t len) {
	// printf("Hashing %.*s\n", (int)len, name);
	uint64_t hash = 0;
	while (len--) hash = (hash << 8) + *name++;
	return hash;
}

Location* ParseLocations(char** lines, size_t linesCount) {
	Location* locations = calloc(linesCount, sizeof(Location));
	if (!locations) return NULL;

	regex_t reg;
	if (regcomp(&reg, EXPR_LOCATION_ALL, REG_EXTENDED)) {
		free(locations);
		return NULL;
	}

	regmatch_t matches[16];

	for (size_t i = 0; i < linesCount; i++) {
		const char* line = lines[i];
		if (regexec(&reg, line, 16, matches, 0) == REG_NOMATCH) continue;

#define IsMatchValid(idx) (matches[(idx)].rm_so != -1)
#define GetMatchLen(idx) (matches[(idx)].rm_eo - matches[(idx)].rm_so)
#define GetMatchStr(idx) (line + matches[(idx)].rm_so)
#define MatchParseHash(idx) HashLocationID(GetMatchStr((idx)), GetMatchLen((idx)))
#define MatchParseInt(idx) atoi(GetMatchStr((idx)))

		locations[i].id = MatchParseHash(IDX_LOC_ID);

		// printf("%s\n", line);
		// for (size_t j = 0; j < 16; j++) {
		// if (!IsMatchValid(j)) continue;
		// printf("\t[%zu]: '%.*s'\n", j, (int)(GetMatchLen(j)), GetMatchStr(j));
		// }

		if (IsMatchValid(IDX_LOC_ABSOLUTE)) {
			locations[i].type = LOC_ABSOLUTE;
			locations[i].offset.x = MatchParseInt(IDX_LOC_ABSOLUTE_X);
			locations[i].offset.y = MatchParseInt(IDX_LOC_ABSOLUTE_Y);
		} else if (IsMatchValid(IDX_LOC_OFFSET)) {
			locations[i].type = LOC_OFFSET;
			locations[i].offset.x = MatchParseInt(IDX_LOC_OFFSET_X);
			locations[i].offset.y = MatchParseInt(IDX_LOC_OFFSET_Y);
			locations[i].relA = MatchParseHash(IDX_LOC_OFFSET_O);
			locations[i].relB = locations[i].relA;
		} else if (IsMatchValid(IDX_LOC_BETWEEN)) {
			locations[i].type = LOC_BETWEEN;
			locations[i].relA = MatchParseHash(IDX_LOC_BETWEEN_A);
			locations[i].relB = MatchParseHash(IDX_LOC_BETWEEN_B);
		}
	}

	regfree(&reg);
	qsort(locations, linesCount, sizeof(Location), (__compar_fn_t)CompareLocations);
	return locations;
}

void PrintHash(uint64_t id) {
	for (size_t i = 0; i < 8; i++) {
		char c = (id >> 56) & 0xFF;
		if (c) printf("%c", c);
		id <<= 8;
	}
}

void PrintVec2(Vec2 pos) { printf("%" PRIi64 ",%" PRIi64 "", pos.x, pos.y); }

void PrintLocations(Location* locations, size_t len) {
	for (size_t i = 0; i < len; i++) {
		Location loc = locations[i];
		PrintHash(loc.id);
		printf(" (%08zu)", loc.id);
		if (loc.type == LOC_ABSOLUTE) {
			printf(" is at ");
			PrintVec2(loc.offset);
		} else if (loc.type == LOC_OFFSET) {
			printf(" is ");
			PrintVec2(loc.offset);
			printf(" from ");
			PrintHash(loc.relA);
		} else if (loc.type == LOC_BETWEEN) {
			printf(" is between ");
			PrintHash(loc.relA);
			printf(" and ");
			PrintHash(loc.relB);
		}

		printf(" (");
		Vec2 pos = GetLocationPos(locations, len, loc.id);
		PrintVec2(pos);
		printf(")\n");
	}
}

int main(void) {
	size_t count = 0;
	char** lines = GetFileLines("input.txt", &count, false);
	if (!lines) exit(EXIT_FAILURE);

	Location* locations = ParseLocations(lines, count);
	FreeLines(lines);

	Vec2 shovelPos = GetLocationPos(locations, count, HashLocationID("SHOVEL", 6));
	printf("SHOVEL is at: ");
	PrintVec2(shovelPos);
	printf("\n");

	free(locations);
}
