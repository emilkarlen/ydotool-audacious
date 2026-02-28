#include <unistd.h>
#include <errno.h>
#include <stdlib.h>
#include <stdio.h>

#define BUFSIZE 128

long get_pos_in_seconds_or_exit() {
  long ret_val = -1;
  char *cmd = "audtool --current-song-output-length-seconds";

  char buf[BUFSIZE] = {0};
  FILE *fp;

  if ((fp = popen(cmd, "r")) == NULL) {
    perror("Error opening pipe to cmd");
    exit(2);
  }

  if (fgets(buf, BUFSIZE, fp) != NULL) {
    ret_val = strtol(buf, NULL, 10);
  }
  else {
    perror("Failed to read output from cmd");
  }

  if (pclose(fp)) {
    perror("Command not found or exited with error status");
    exit(2);
  }
  if (ret_val < 0) exit(2);
  
  return ret_val;
}
