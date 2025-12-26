#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <windows.h>

int counter = 1;

DWORD WINAPI FunProc()
{
	counter++;
	char buffer[200];

	sprintf(buffer, "%d", counter);

	MessageBoxA(0, buffer, "ÂÔÂÔÂ", 0);
}


int WINAPI WinMain()
{
	HANDLE thread;

	while (1)
	{
		thread = CreateThread(NULL, 0, FunProc, 0, 0 , 0);
		Sleep(5000);
		TerminateThread(thread, 0);
	}
}