#include "scanner.h"
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

void usage(const char *prg_name)
{
	printf("USAGE: %s [file_path]\n", prg_name);
}

void interactive()
{
	char buf[1024];
	printf("> ");
	while (fgets(buf, sizeof(buf), stdin) != NULL) {
		scanInit(buf);
		struct Token token;
		for (;;) {
			token = scan();
			if (token.type == TOKEN_EOF)
				break;
			if (token.type == TOKEN_IDENTIFIER)
				printf("(id)");
			if (token.type == TOKEN_ERROR)
				printf("(?)");
			printf("%.*s ", token.len, token.start);
		}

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
