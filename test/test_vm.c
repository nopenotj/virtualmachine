#include "../src/chunk.h"
#include "../src/vm.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

int main(int argc, char *argv[])
{

  int fd[2];
  int _stdout = dup(1);
  pipe(fd);
  dup2(fd[1], 1);

  struct chunk c;
  initVm();
  init_chunk(&c);
  
  write_chunk(&c, OP_CONSTANT, 1);
  write_chunk(&c, add_constant(&c, 1), 1);

  write_chunk(&c, OP_CONSTANT, 1);
  write_chunk(&c, add_constant(&c, 2), 1);
  write_chunk(&c, OP_ADD, 1);

  // print 3
  write_chunk(&c, OP_PRINT, 1);

  write_chunk(&c, OP_CONSTANT, 1);
  write_chunk(&c, add_constant(&c, 63), 1);
  write_chunk(&c, OP_MULTIPLY, 1);

  // print 189
  write_chunk(&c, OP_PRINT, 1);

  interpret(&c);
  fflush(stdout);

  // Restore stdout
  dup2(_stdout,1);

  // Read vm output
  char buf[64];
  int rv = read(fd[0], buf, sizeof(buf));
  if (rv == -1) perror("read");
  
  // printf("-----vm----\n%s--------\n",buf);

  // Assert vm output
  assert(strcmp(buf,"3\n189\n") == 0);
  printf("[test_vm] Passed!\n");
  return 0;
}
