#include "kernel/types.h"
#include "user/user.h"

int main(int argc, char* argv[]) {
  int pipefd_1[2], pipefd_2[2];
  pipe(pipefd_1);
  pipe(pipefd_2);
  char buf_parent[] = {'p'};
  char buf_child[] = {'c'};
  char buf_received[] = {'\0'};
  int ret = fork();
  if (ret == 0) {
    // child
    close(pipefd_1[1]);
    close(pipefd_2[0]);
    read(pipefd_1[0], buf_received, 1);
    // printf("%d: received ping\n", getpid());
    printf("%d: received ping, received: %s\n", getpid(), buf_received);
    write(pipefd_2[1], buf_child, 1);
    exit(0);
  } else {
    close(pipefd_1[0]);
    close(pipefd_2[1]);
    write(pipefd_1[1], buf_parent, 1);
    read(pipefd_2[0], buf_received, 1);
    // printf("%d: received pong\n", getpid());
    printf("%d: received pong, received: %s\n", getpid(), buf_received);
    exit(0);
  }
}

