#pragma once
#include <stddef.h>
#include <stdint.h>
#include "chunk.h"
void disassemble_chunk(struct chunk* c, const char* name);
size_t disassemble_instruction(struct chunk* c, size_t off);
