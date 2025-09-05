#include "kernel/types.h"
#include "user/user.h"

int main(int argc, char *argv[]) {
  if (argc != 2) {
    fprintf(2, "Usage: %s <seconds>\n", argv[0]);
    exit(1);
  }
  
  int seconds = atoi(argv[1]);
  if (seconds <= 0) {
    fprintf(2, "Error: seconds must be positive int\n");
    exit(1);
  }
  int ret = sleep(seconds);
  if (ret < 0) {
    fprintf(2, "Sleep failed\n");
    exit(ret);
  }
  exit(ret);
}