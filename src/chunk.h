#pragma once
#include <stddef.h>
#include <stdint.h>
#include "value.h"
enum op_codes {
	OP_RETURN,
	OP_CONSTANT,
	OP_PRINT,

  OP_NEGATE,

	// Binary Operators
	OP_ADD,
	OP_SUBTRACT,
	OP_MULTIPLY,
	OP_DIVIDE,
};

struct chunk {
	size_t capacity;
	size_t size;
	uint8_t *code;
	struct ValueArray constants;
	int *line;
};

void init_chunk(struct chunk *c);
void write_chunk(struct chunk *c, uint8_t byte, int line);
void delete_chunk(struct chunk *c);
size_t add_constant(struct chunk *c, Value v);
