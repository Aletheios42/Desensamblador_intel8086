#include "desensamblador.h"

int sumidero(uint8_t op, FILE *f) {
  printf("Opcode de instrución inválido\n");
  return 1;
}

typedef int (*handler_t)(uint8_t op, FILE *f);
static const handler_t T[256] = {
  [0x00 ... 0xFF] = sumidero,
};

int main(int ac, char **av) {
  if (ac != 2)
    return (fprintf(stderr, "Uso: %s <binario>\n", av[0]), 1);

  FILE *f = fopen(av[1], "rb");
  if (!f) return perror("fopen"), 2;

  int op, err = 0;
  puts("bits 16");
  while (!err && (op = fgetc(f)) != EOF)
    err = !T[op] || T[op](op, f);

  err |= ferror(f);
  fclose(f);
  return err ? 3 : 0;
}
