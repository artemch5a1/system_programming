#include <dlfcn.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>
#include <stdio.h>
#include <pthread.h>
#include <string.h>
#include <stdlib.h>

#define PATHSERVER "/tmp/FIFOserver"
#define PATHCLIENT "/tmp/FIFOclient"
#define SIZE_BUFFER 200

typedef struct server
{
    char clientName[SIZE_BUFFER];
    char text[SIZE_BUFFER];
} DATA;

int main()
{
    char* buffer = (char*)calloc(SIZE_BUFFER, sizeof(char));

    DATA data = {"/tmp/FIFOclient", ""};

    while(1)
    {
        mkfifo(PATHCLIENT, 0664);

        printf("\nНапишите серверу: \n");

        int hWrite = open(PATHSERVER, O_WRONLY);

        gets(buffer);

        strncpy(data.text, buffer, sizeof(char) * SIZE_BUFFER);

        write(hWrite, &data, sizeof(DATA));

        close(hWrite);

        int hRead = open(PATHCLIENT, O_RDONLY);

        char answer[SIZE_BUFFER];

        read(hRead, &answer, sizeof(char) * SIZE_BUFFER);

        printf("%s - ответ", answer);

        close(hRead);
    }
}