#include "kernel/types.h"
#include "kernel/fcntl.h"
#include "user/user.h"

int
main(void)
{
  int fd = open("test.txt", O_CREATE | O_RDWR);
  char buf[6] = {0};

  write(fd, "HelloWorld", 10);

  lseek(fd, 5, SEEK_SET);
  read(fd, buf, 5);

  printf("%s\n", buf);

  close(fd);
  exit(0);
}