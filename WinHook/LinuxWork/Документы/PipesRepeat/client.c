#include <dlfcn.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>
#include <stdio.h> 
#include <pthread.h>
#include <string.h>
#include <stdlib.h>
#include <malloc.h>

#define PATH_SERVER "/tmp/FIFOserver"
#define PATH_CLIENT "/tmp/FIFOclient"

#define SIZE_BUFFER 200

typedef struct
{
    char clientName[SIZE_BUFFER];
    char text[SIZE_BUFFER];
} DATA;

int main()
{
    char* buffer = calloc(SIZE_BUFFER, sizeof(char));

    DATA data = {PATH_CLIENT, ""};

    while(1)
    {
        printf("\nНапишите серверу: \n");

        gets(buffer);

        strncpy(data.text, buffer, sizeof(char) * SIZE_BUFFER);

        int hWrite = open(PATH_SERVER, O_WRONLY);

        write(hWrite, &data, sizeof(DATA));

        close(hWrite);

        int hRead = open(PATH_CLIENT, O_RDONLY);

        
        read(hRead, buffer, sizeof(char) * SIZE_BUFFER);

        

        printf("\nСервер говорит: %s\n", buffer);

        close(hRead);
    }
}