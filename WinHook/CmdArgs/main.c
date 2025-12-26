#include <stdio.h>

int main(int argc, char* argv[])
{
	system("chcp 1251>nul");

	for (int i = 0; i < argc; i++) 
	{
		printf("%s\n", argv[i]);
	}

	int a = 0;

	scanf_s("%d", &a);
}