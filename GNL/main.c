#include <fcntl.h> 
#include <stdio.h>
#include "get_next_line.h"
int main(void)
{

    int fd = open("test.txt",O_RDONLY);
   //printf("main :%s",);
   get_next_line(fd);
}