#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

typedef struct
{
    int sec;
    int min;
    int hour;
    int isPaused;
} Sec;

Sec sec;

pthread_mutex_t mt;

void* hk[2];

void* SecProc(void* arg)
{
    while(1)
    {
        if(sec.isPaused == 0)
        {

            //pthread_mutex_lock(&mt);

            sec.sec++;

            if(sec.sec > 59)
            {
                sec.sec = 0;
                sec.min++;
            }

            if(sec.min > 59)
            {
                sec.min = 0;
                sec.hour++;
            }

            //pthread_mutex_unlock(&mt);

            sleep(1);
        }
    }
}

void* ControlSec(void* arg)
{
    printf("0 - запуск\n");
    printf("1 - остановка\n");
    printf("2 - сбросить\n");
    printf("3 - показать\n");
    printf("4 - отключить прогу\n");

    while(1)
    {
        int choice = 0;

        scanf("%d", &choice);

        switch (choice)
        {
        case 0:
            sec.isPaused = 0;
            break;

        case 1:
            sec.isPaused = 1;
            break;

        case 2:
            sec.isPaused = 1;
            sec.hour = 0;
            sec.min = 0;
            sec.sec = 0;
            break;

        case 3:
            printf("%d : %d : %d\n", sec.hour, sec.min, sec.sec);
            break;

        default:
            exit(0);
            break;
        }
    }
}

int main()
{
    sec.isPaused = 1;

    pthread_mutex_init(&mt, 0);

    pthread_create(&hk[0], 0, SecProc, 0);


    pthread_create(&hk[1], 0, ControlSec, 0);


    pthread_join(hk[0], 0);

    pthread_join(hk[1], 0);

    pthread_mutexattr_destroy(&mt);

    printf("Иди нахуй\n\n");
}