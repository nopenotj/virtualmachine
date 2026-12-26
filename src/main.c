#include "chunk.h"
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include "compiler.h"
#include "debug.h"
#include "vm.h"

void usage(const char *prg_name)
{
	printf("USAGE: %s [file_path]\n", prg_name);
}

void interactive()
{
  initVm();
	char buf[1024];
	printf("> ");
	while (fgets(buf, sizeof(buf), stdin) != NULL) {
    struct chunk chunk;
    init_chunk(&chunk);
    compile(buf, &chunk);

    // DEBUGGIN STMTS
    disassemble_chunk(&chunk, "DISSEMBLY");
    interpret(&chunk);
    printf("%g", *(vm.sp - 1));

    // Next prompt
		printf("\n> ");
	};
	printf("\nExiting..\n");
}

int main(int argc, char *argv[])
{
	if (argc == 1) {
		// interactive mode
		interactive();
	} else if (argc == 2) {
		// read src file
		fprintf(stderr, "Not implemented yet.\n");
		return -1;
	} else {
		usage(argv[0]);
		return 1;
	}
}
