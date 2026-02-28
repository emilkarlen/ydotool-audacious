#include <unistd.h>
#include <errno.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include "transl-keyboard.h"
#include "audtool.h"

static char* const ydotool_exe_name = "ydotool";
static char* const ydotool_cmd_type = "type";

#define BUFSIZE 128


struct hms {
  int h;
  int m;
  int s;
};

struct pre_post_str {
  char *pre;
  char *post;
};

struct hms get_pos_in_hms(long pos_in_secs)
{
  long h = pos_in_secs / (60*60);
  pos_in_secs -= 60 * 60 * h;
  long m = pos_in_secs / 60;
  pos_in_secs -= 60 * m;
  long s = pos_in_secs;

  struct hms ret_val = {
    (int) h,
    (int) m,
    (int) s,
  };

  return ret_val;
}

struct hms get_pos()
{
  return get_pos_in_hms(get_pos_in_seconds_or_exit());
}

void pos_to_str(char *buf, struct hms pos)
{
  if (pos.h > 0)
    sprintf(buf, "%d:%02d:%02d", pos.h, pos.m, pos.s);
  else
    sprintf(buf, "%02d:%02d", pos.m, pos.s);
}

void output_str(char *s)
{
  adjust_l_se_m_pc105(s);

  char *const argv[] = {
    ydotool_exe_name,
    ydotool_cmd_type,
    s,
    (char*) NULL
  };

  execv(ydotool_exe_name, argv);
}

void do_it(int is_test, long time_shift_sec, struct pre_post_str pp)
{
  char buf_ts[BUFSIZE];
  char buf_all[BUFSIZE];

  long ts_sec = get_pos_in_seconds_or_exit();
  ts_sec += time_shift_sec;
  
  struct hms pos_in_hms = get_pos_in_hms(ts_sec);

  pos_to_str(buf_ts, pos_in_hms);
  sprintf(buf_all, "%s%s%s", pp.pre, buf_ts, pp.post);

  if (is_test)
    puts(buf_all);
  else
    output_str(buf_all);
}

int main(int argc, char** argv)
{
  struct pre_post_str pp = { "", "" };
  const char *opt_time_shift = "--time-shift-s=";
  const size_t opt_time_shift_len = strlen(opt_time_shift);
    
  long time_shift_ms = 0;

  int is_test = 0;
  if (argc != 0) {
    --argc; ++argv;
  }

  // debug option
  if (argc != 0 && strcmp(*argv, "-X") == 0) {
      is_test = 1;
      --argc;
      ++argv;
  }

  // time shift option
  if (argc != 0 && strncmp(opt_time_shift, argv[0], opt_time_shift_len) == 0) {
      time_shift_ms = strtol(argv[0] + opt_time_shift_len, 0, 10);
      printf("time shift: %d\n", time_shift_ms);
      --argc; ++argv;
  }

  // pre string argument
  if (argc != 0) {
    pp.pre = *argv;
    --argc; ++argv;
  }

  // post string argument
  if (argc != 0) {
    pp.post = *argv;
    --argc; ++argv;
  }

    do_it(is_test, time_shift_ms, pp);
}
