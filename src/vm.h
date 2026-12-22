#pragma once
#include "chunk.h"
#include <stddef.h>

struct Vm {
  struct chunk *chunk;
  uint8_t *ip;

  Value stack[1024];
  Value *sp;
};

enum InterpretResult {
  INTERPRET_OK,
  INTERPRET_ERROR,
};

extern struct Vm vm;

void initVm();
void push(Value v);
Value pop();

enum InterpretResult interpret(struct chunk *chunk);
