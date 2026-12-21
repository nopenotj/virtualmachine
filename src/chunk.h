#pragma once
#include <stddef.h>
#include <stdint.h>
#include "value.h"
enum op_codes {
  OP_RETURN,
  OP_CONSTANT,
};

struct chunk {
  size_t capacity;
  size_t size;
  uint8_t* code;
  struct ValueArray constants;
  int* line;
};

void init_chunk(struct chunk* c);
void write_chunk(struct chunk* c, uint8_t byte, int line);
void delete_chunk(struct chunk* c);
size_t add_constant(struct chunk* c, Value v);
