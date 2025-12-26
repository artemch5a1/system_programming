#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>

void message() //выводит всплывающее сообщение
{
  int counter = 0;
  char str[100];
  while (1) {
    counter++;
    sprintf(str,"notify-send \"count = %d\"", counter);
    system(str);
    sleep(5);
  }
}

int main()
{
  switch (fork())
  {
    case -1: return -1;
    case 0: break; //ребенка
    default: _exit(EXIT_SUCCESS); //завершение родителя
  }
  if (setsid() == -1) return -1; //Ребенка становится лидером новой сессии  
  message();
}