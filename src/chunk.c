#include "chunk.h"
#include "mem.h"
#include "value.h"

void init_chunk(struct chunk* c){
  c->capacity = 0;
  c->size = 0;
  c->code = NULL;

  init_valuearray(&c->constants);
}

void write_chunk(struct chunk* c, uint8_t byte, int line){

  if (c->size + 1 >= c->capacity) {
    size_t old_capacity = c->capacity;
    c->capacity = GROW_CAPACITY(old_capacity);
    c->code = GROW_ARRAY(uint8_t, c->code, old_capacity, c->capacity);
    c->line = GROW_ARRAY(int, c->line, old_capacity, c->capacity);
  }
  c->code[c->size] = byte;
  c->line[c->size] = line;
  c->size++;
}

void delete_chunk(struct chunk* c){
  FREE_ARRAY(uint8_t, c->code, c->capacity); 
  delete_valuearray(&c->constants);
  init_chunk(c);
}

size_t add_constant(struct chunk* c, Value v) {
  add_valuearray(&c->constants, v);
  return c->constants.size - 1; 
}
