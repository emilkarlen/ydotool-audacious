#include <ctype.h>
#include <stdio.h>

int main(int argc, char **argv)
{
  for (int i = 0; i < 0x100; ++i) {
    if (i % 16 == 0)
      printf("\n\t// 0x%02x - 0x%02x\n", i, i + 15);
    printf("\t0x%02x,", i);
    if (isgraph(i))
      printf(" // '%c'", i);
      puts("");
  }
}
