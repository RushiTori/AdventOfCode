#include <regex.h>

#include "aoc.h"

#define GRAPH_WIDTH 4
#define GRAPH_HEIGHT 10000
#define GRAPH_SIZE (GRAPH_WIDTH * GRAPH_HEIGHT)

typedef struct Graph {
	int16_t links[GRAPH_SIZE];
	bool nodeValid[GRAPH_HEIGHT];
	int16_t distancesFrom1[GRAPH_HEIGHT];
	int16_t distancesFrom2[GRAPH_HEIGHT];
	int16_t distancesFrom3[GRAPH_HEIGHT];
} Graph;

#define LINK_PATTERN "([0-9]+)-([0-9]+),?([0-9]+)?,?([0-9]+)?,?([0-9]+)?"

#define IsMatchValid(match) ((match).rm_so != -1)

void GraphAddLink(Graph* g, int16_t a, int16_t b) {
	for (size_t i = 0; i < GRAPH_WIDTH; i++) {
		if (g->links[a * GRAPH_WIDTH + i] != -1) continue;
		g->links[a * GRAPH_WIDTH + i] = b;
		break;
	}

	for (size_t i = 0; i < GRAPH_WIDTH; i++) {
		if (g->links[b * GRAPH_WIDTH + i] != -1) continue;
		g->links[b * GRAPH_WIDTH + i] = a;
		break;
	}

	g->nodeValid[a] = true;
	g->nodeValid[b] = true;
}

Graph GraphParse(char** lines) {
	Graph g = (Graph){0};
	for (size_t i = 0; i < GRAPH_SIZE; i++) {
		g.links[i] = -1;
		g.distancesFrom1[i] = -1;
		g.distancesFrom2[i] = -1;
		g.distancesFrom3[i] = -1;
	}
	regex_t reg;
	if (regcomp(&reg, LINK_PATTERN, REG_EXTENDED)) return g;

	regmatch_t matches[8] = {0};
	while (*lines) {
		int res = regexec(&reg, *lines, 8, matches, 0);
		if (!res) {
			int16_t node = atoi(*lines);
			for (size_t i = 0; i < GRAPH_WIDTH; i++) {
				if (!IsMatchValid(matches[2 + i])) continue;
				int16_t other = atoi(*lines + matches[2 + i].rm_so);
				GraphAddLink(&g, node, other);
			}
		}
		lines++;
	}

	regfree(&reg);
	return g;
}

bool GraphIsNodeValid(const Graph* g, int16_t node) {
	if (node < 0 || node >= GRAPH_HEIGHT) return false;
	if (!g->nodeValid[node]) return false;
	return true;
}

size_t GraphGetNodeLinkCount(const Graph* g, int16_t node) {
	if (!g->nodeValid[node]) return 0;
	size_t count = 0;
	if (GraphIsNodeValid(g, g->links[node * 4 + 0])) count++;
	if (GraphIsNodeValid(g, g->links[node * 4 + 1])) count++;
	if (GraphIsNodeValid(g, g->links[node * 4 + 2])) count++;
	if (GraphIsNodeValid(g, g->links[node * 4 + 3])) count++;
	return count;
}

size_t GraphGetNodeCount(const Graph* g) {
	size_t count = 0;
	for (size_t i = 0; i < GRAPH_HEIGHT; i++) {
		if (GraphIsNodeValid(g, i)) count++;
	}
	return count;
}

void GraphRemoveNode(Graph* g, int16_t node) {
	if (!GraphIsNodeValid(g, node)) return;
	g->nodeValid[node] = false;

	for (size_t i = 0; i < GRAPH_WIDTH; i++) {
		int16_t other = g->links[node * GRAPH_WIDTH + i];
		if (!GraphIsNodeValid(g, other)) continue;
		for (size_t j = 0; j < GRAPH_WIDTH; j++) {
			if (g->links[other * GRAPH_WIDTH + j] != node) continue;
			g->links[other * GRAPH_WIDTH + j] = -1;
		}
	}
}

size_t GraphGetLowestLinkCount(const Graph* g) {
	if (!GraphGetNodeCount(g)) return 0;
	size_t lowest = 4;
	for (size_t i = 0; i < GRAPH_HEIGHT; i++) {
		if (!GraphIsNodeValid(g, i)) continue;
		size_t count = GraphGetNodeLinkCount(g, i);
		if (count < lowest) lowest = count;
	}
	return lowest;
}

int16_t GraphGetMiddleNode(const Graph* g) {
	Graph curr = *g;

	while (GraphGetNodeCount(&curr) > 1) {
		size_t lowest = GraphGetLowestLinkCount(&curr);
		Graph next = curr;
		for (size_t i = 0; i < GRAPH_HEIGHT; i++) {
			size_t count = GraphGetNodeLinkCount(&curr, i);
			if (count == lowest) GraphRemoveNode(&next, i);
		}
		curr = next;
	}

	int16_t middleNode = -1;
	for (size_t i = 0; i < GRAPH_HEIGHT; i++) {
		if (!GraphIsNodeValid(&curr, i)) continue;
		middleNode = i;
		break;
	}

	return middleNode;
}

void GraphInitDistances(Graph* g, int16_t origin) {
	int16_t* distances = NULL;

	switch (origin) {
		case 1: distances = g->distancesFrom1; break;
		case 2: distances = g->distancesFrom2; break;
		case 3: distances = g->distancesFrom3; break;
		default: return;
	}

	int16_t queue[GRAPH_HEIGHT];
	size_t head = 0;
	size_t tail = 0;

	distances[origin] = 0;
	queue[tail++] = origin;

	while (head < tail) {
		int16_t node = queue[head++];
		for (size_t i = 0; i < GRAPH_WIDTH; i++) {
			int16_t other = g->links[node * GRAPH_WIDTH + i];
			if (!GraphIsNodeValid(g, other)) continue;
			if (distances[other] != -1) continue;
			distances[other] = distances[node] + 1;
			queue[tail++] = other;
		}
	}
}

typedef struct Vec2 {
	int16_t x, y;
} Vec2;

#define MathMax(a, b) (((a) > (b)) ? (a) : (b))
#define MathMin(a, b) (((a) < (b)) ? (a) : (b))
#define MathAbs(n) (((n) < 0) ? -(n) : (n))

void GraphGetNodeCoords(Graph* g, int16_t node) {
	GraphInitDistances(g, 1);
	GraphInitDistances(g, 2);
	GraphInitDistances(g, 3);

	Vec2 a = (Vec2){.x = 30, .y = 47};
	Vec2 b = (Vec2){.x = 59, .y = 29};
	Vec2 c = (Vec2){.x = 35, .y = 56};

	int64_t dA = g->distancesFrom1[node];
	int64_t dB = g->distancesFrom2[node];
	int64_t dC = g->distancesFrom3[node];

	int64_t uA = a.x + a.y;
	int64_t vA = a.x - a.y;

	int64_t uB = b.x + b.y;
	int64_t vB = b.x - b.y;

	int64_t uC = c.x + c.y;
	int64_t vC = c.x - c.y;

	int64_t uMin = MathMax(MathMax(uA - dA, uB - dB), uC - dC);
	int64_t uMax = MathMin(MathMin(uA + dA, uB + dB), uC + dC);

	int64_t vMin = MathMax(MathMax(vA - dA, vB - dB), vC - dC);
	int64_t vMax = MathMin(MathMin(vA + dA, vB + dB), vC + dC);

	if (MathAbs(dA - dB) > MathAbs(a.x - b.x) + MathAbs(a.y - b.y)) printf("Invalid distances A-B\n");
	if (MathAbs(dA - dC) > MathAbs(a.x - c.x) + MathAbs(a.y - c.y)) printf("Invalid distances A-C\n");
	if (MathAbs(dB - dC) > MathAbs(b.x - c.x) + MathAbs(b.y - c.y)) printf("Invalid distances B-C\n");

	for (int64_t u = uMin; u <= uMax; u++) {
		for (int64_t v = vMin; v <= vMax; v++) {
			if (MathAbs(u - uA) != dA && MathAbs(v - vA) != dA) continue;
			if (MathAbs(u - uB) != dB && MathAbs(v - vB) != dB) continue;
			if (MathAbs(u - uC) != dC && MathAbs(v - vC) != dC) continue;
			if ((u + v) % 2 != 0) continue;

			int pX = (u + v) / 2;
			int pY = (u - v) / 2;
			if (pX < 0 || pY < 0) continue;

			printf("2026 could be at: %" PRIi16 ",%" PRIi16 " (y,x)\n", pY, pX);
		}
	}
}

int main(void) {
	size_t linesCount = 0;
	char** lines = GetFileLines("input.txt", &linesCount, false);
	if (!lines) exit(EXIT_FAILURE);

	Graph g = GraphParse(lines);
	FreeLines(lines);

	int16_t middle = GraphGetMiddleNode(&g);
	printf("Middle: %" PRIi16 "\n", middle);

	GraphGetNodeCoords(&g, 2026);
}
