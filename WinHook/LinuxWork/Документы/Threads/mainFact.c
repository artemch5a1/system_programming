#include <stdio.h>
#include <pthread.h>


void* Fact(void* arg)
{
    int n = *(int*)arg;

    long long result = 1;
    for(int i = 0; i <= n; i++)
    {
        result *= n;
        if(result < 0)
        {
            
        }
    }
}


int main()
{

}