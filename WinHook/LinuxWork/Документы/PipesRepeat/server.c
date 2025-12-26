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

#define SIZE_BUFFER 200

typedef struct
{
    char clientName[SIZE_BUFFER];
    char text[SIZE_BUFFER];
} DATA;


int main()
{
    char* buffer = calloc(SIZE_BUFFER, sizeof(char));

    mkfifo(PATH_SERVER,0664);


    DATA data;

    while(1)
    {
        int hRead = open(PATH_SERVER, O_RDONLY);

        read(hRead, &data, sizeof(DATA));

        

        printf("\nКлиент по имени %s говорит нам: %s\n", data.clientName, data.text);

        close(hRead);


        printf("\nОтвет клиенту: \n");


        gets(buffer);

        int hWrite = open(data.clientName, O_WRONLY);

        char answer[SIZE_BUFFER];
        
        strncpy(answer, buffer, sizeof(char) * SIZE_BUFFER);

        write(hWrite, &answer, sizeof(char) * SIZE_BUFFER);

        close(hWrite);
    }
}
