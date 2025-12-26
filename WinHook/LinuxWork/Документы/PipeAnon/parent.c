#include <stdio.h>
#include <dlfcn.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>
#include <stdio.h>
#include <pthread.h>
#include <string.h>
#include <stdlib.h>

#define PATH "Child"

int main()
{

    int phd[2];

    pipe(phd);

    switch (fork())
    {
    case -1:
        return;
        break;
    
    case 0:
        int result;
        do
        {
           char buffer[200];
           result = read(phd[0], buffer, 1);
           printf("%s - вот такую хуйню прислал родитель\n", buffer);
        } while (result != 0);
        _exit(0);
        break;

    default:
        write(phd[1], "Hello", sizeof(char) * 5);
        wait(0);
        _exit(0);
        break;
    }
}