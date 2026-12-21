#pragma once

#include <stddef.h>
typedef double Value;
struct ValueArray {
  size_t size;
  size_t capacity;
  Value* values;
};

void init_valuearray(struct ValueArray* va);
void add_valuearray(struct ValueArray* va, Value v);
void delete_valuearray(struct ValueArray* va);
