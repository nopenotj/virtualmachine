
#include "debug.h"
#include "chunk.h"
#include <stdio.h>

void disassemble_chunk(struct chunk *c, const char *name)
{
	printf("==%s ==\n", name);
	for (int offset = 0; offset < c->size;) {
		if (offset == 0 || c->line[offset] != c->line[offset - 1]) {
			printf("%-3d ", c->line[offset]);
		} else {
			printf(" |  ");
		}
		offset = disassemble_instruction(c, offset);
	}
}

size_t disassemble_instruction(struct chunk *c, size_t off)
{
	printf("%04zu ", off);
	enum op_codes op = c->code[off++];

	switch (op) {
	case OP_RETURN: printf("OP_RETURN\n"); return off;
	case OP_MULTIPLY: printf("OP_MULTIPLY\n"); return off;
	case OP_ADD: printf("OP_ADD\n"); return off;
	case OP_DIVIDE: printf("OP_DIVIDE\n"); return off;
	case OP_SUBTRACT: printf("OP_SUBTRACT\n"); return off;
	case OP_CONSTANT:
		printf("%-16s %d '%g'\n", "OP_CONSTANT", c->code[off],
		       c->constants.values[c->code[off]]);
		return ++off;
	default:
		printf("Unknown OP\n");
		return off;
	}
}
