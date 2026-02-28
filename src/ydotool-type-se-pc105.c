#include <stdlib.h>
#include <string.h>

#include "ydotool-type.h"


size_t get_num_chars(int argc, char** argv)
{
  size_t ret_val = 0;

  while (argc) {
    ret_val += strlen(argv[0]);
    --argc;
    ++argv;
  }

  return ret_val;
}

char* concat(int strc, char** strv)
{
  size_t tot_num_chars = get_num_chars(strc, strv);
  size_t current_len;
  char* buff = malloc(tot_num_chars + 1);
  char* dst = buff;
  
  while (strc > 1) {
    current_len = strlen(strv[0]);
    memcpy(dst, strv[0], current_len);
    dst += current_len;
    --strc;
    ++strv;
  }
  if (strc == 1)
    strcpy(dst, strv[0]);
  else
    dst[0] = 0;
 
  return buff;
}

void do_it(int strc, char** strv)
{
  char *str = concat(strc, strv);
  if (str[0] != 0)
    ydotool_type_kbd__l_se_m_pc105(str);
}

int main(int argc, char** argv)
{
  if (argc != 0) {
    // skip pgm name arg
    --argc; ++argv;
  }
  if (argc != 0)
    do_it(argc, argv);
}
