#include "value.h"
#include "mem.h"
void init_valuearray(struct ValueArray* va){
  va->capacity = 0;
  va->size = 0;
  va->values = NULL;
}
void add_valuearray(struct ValueArray* va, Value v){
  if (va->size + 1 >= va->capacity) {
    size_t old_cap = va->capacity;
    va->capacity = GROW_CAPACITY(old_cap);
    va->values = GROW_ARRAY(Value, va->values, old_cap, va->capacity);
  }
  va->values[va->size++] = v;
}
void delete_valuearray(struct ValueArray* va){
  FREE_ARRAY(Value, va->values, va->capacity);
  init_valuearray(va);
}
