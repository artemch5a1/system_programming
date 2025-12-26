#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <Windows.h>

HANDLE hRead, hWrite;

int main(int argc, char* argv[])
{
	system("chcp 1251");

	hRead = (HANDLE)atoi(argv[0]);

	hWrite = (HANDLE)atoi(argv[1]);

	CloseHandle(hWrite);

	char* buffer = calloc(200, 1);

	DWORD bytes;

	system("pause");

	ReadFile(hRead, buffer, 200, &bytes, 0);

	printf("\n %s - это мы считали из анала\n", buffer);

	return 0;
}