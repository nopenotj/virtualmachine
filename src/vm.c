#include "vm.h"
#include "chunk.h"
#include <stdio.h>

#define BINARY_OP(op)                                                          \
	do {                                                                   \
		Value b = pop();                                               \
		Value a = pop();                                               \
		push(a op b);                                                  \
	} while (0)

struct Vm vm;

void initVm()
{
	vm.sp = vm.stack;
}

enum InterpretResult interpret(struct chunk *chunk)
{
	vm.chunk = chunk;
	vm.ip = chunk->code;
	while (1) {
		switch (*vm.ip) {
		case OP_ADD:
			BINARY_OP(+);
			break;
		case OP_SUBTRACT:
			BINARY_OP(-);
			break;
		case OP_MULTIPLY:
			BINARY_OP(*);
			break;
		case OP_DIVIDE:
			BINARY_OP(/);
			break;
    case OP_NEGATE:
      push(-pop());
      break;
		case OP_CONSTANT:
			push(vm.chunk->constants.values[*++vm.ip]);
			break;
		case OP_RETURN:
			// Return for now
			return INTERPRET_OK;
		case OP_PRINT:
			// primitive print
			printf("%g\n", *(vm.sp - 1));
			break;
		default:
			return INTERPRET_ERROR;
		}
		vm.ip++;
	}
	return INTERPRET_OK;
}

void push(Value v)
{
	*vm.sp++ = v;
}
Value pop()
{
	return *--vm.sp;
}
