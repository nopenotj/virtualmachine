#pragma once
#include "scanner.h"
#include <stdbool.h>
#include "chunk.h"

struct Parser {
  struct Token prev;
  struct Token curr;
  bool hasErr;
};

extern struct Parser parser;

void compile(const char* src, struct chunk *chunk);
