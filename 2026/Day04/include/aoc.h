#ifndef AOC_H
#define AOC_H

#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char* GetFileData(const char* path, size_t* sizeRef);

char** GetFileLines(const char* path, size_t* sizeRef, bool getEmptyLines);

void FreeLines(char** lines);

#endif	// AOC_H
