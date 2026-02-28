#include <unistd.h>
#include <stdio.h>

#include "transl-keyboard.h"

static char* const ydotool_exe_name = "ydotool";
static char* const ydotool_cmd_type = "type";

void (*ydotool_adjust_str)(char*s) = ydotool_adjust_l_se_m_pc105;

void ydotool_type_kbd__l_se_m_pc105(char *s)
{
  (*ydotool_adjust_str)(s);

  char *const argv[] = {
    ydotool_exe_name,
    ydotool_cmd_type,
    s,
    (char*) NULL
  };

  execvp(ydotool_exe_name, argv);
  perror("Failed to execute ydotool");
}
