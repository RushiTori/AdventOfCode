#include "aoc.h"

typedef enum Waypoint {
	WP_R = 0,
	WP_O,
	WP_Y,
	WP_G,
	WP_B,
	WP_V,
	WP_COUNT,
	WP_ERROR = -1,
} Waypoint;

Waypoint GetWaypoint(char c) {
	if (c == 'r') return WP_R;
	if (c == 'o') return WP_O;
	if (c == 'y') return WP_Y;
	if (c == 'g') return WP_G;
	if (c == 'b') return WP_B;
	if (c == 'v') return WP_V;
	return WP_ERROR;
}

void PrintLines(char** lines) {
	while (*lines) printf("%s\n", *lines++);
}

uint64_t GetDistance(char* program) {
	uint64_t dist = 0;

	Waypoint curr = WP_R;
	while (*program) {
		Waypoint next = GetWaypoint(*program++);
		if (next == WP_ERROR) continue;
		int d = next - curr;
		if (d <= 0) d += 6;
		dist += d;
		curr = next;
	}

	return dist;
}

uint64_t GetMaxDistance(char* program) {
	uint64_t lt[WP_COUNT] = {0};
	while (*program) lt[GetWaypoint(*program++)]++;

	uint64_t dist = lt[WP_R] * 6;
	Waypoint curr = WP_R;
	for (Waypoint i = WP_V; i > WP_R; i--) {
		if (!lt[i]) continue;
		int d = i - curr;
		if (d <= 0) d += 6;
		dist += d;
		dist += (lt[i] - 1) * 6;
		curr = i;
	}

	return dist;
}

int main(void) {
	size_t size = 0;
	char* program = GetFileData("input.txt", &size);
	if (!program) exit(EXIT_FAILURE);

	uint64_t dist = GetDistance(program);
	printf("Distance: %" PRIu64 "\n", dist);

	uint64_t maxDist = GetMaxDistance(program);
	printf("Max Distance: %" PRIu64 "\n", maxDist);

	free(program);
}
