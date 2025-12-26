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
#define SIZE_BUFFER 200

typedef struct server
{
    char clientName[200];
    char text[200];
} DATA;


int main()
{
    mkfifo(PATHSERVER,0664);

    char* buffer = (char*)calloc(SIZE_BUFFER, sizeof(char));

    DATA data;

    while(1)
    {
        int hRead = open(PATHSERVER, O_RDONLY);

        read(hRead, &data, sizeof(DATA));

        printf("\n Клиент по имени %s пишет нам: %s", data.clientName, data.text);

        close(hRead);

        printf("\nОтветьте клиенту: \n");

        gets(buffer);


        char answer[SIZE_BUFFER];

        strncpy(answer, buffer, sizeof(char) * SIZE_BUFFER);

        int hWrite = open(data.clientName, O_WRONLY);

        write(hWrite, &answer, sizeof(char) * SIZE_BUFFER);

        close(hWrite);
    }
}