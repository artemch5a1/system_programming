#include <stdio.h>
#include <windows.h>


CRITICAL_SECTION ct = { 0 };
int sharedInt = 0;


DWORD WINAPI InvokeThreadIncrement(void* arg) 
{
	for (int i = 0; i < 1000000; i++) 
	{
		EnterCriticalSection(&ct);
		sharedInt += *(int*)arg;
		LeaveCriticalSection(&ct);
	}
}

int main()
{
	system("chcp 1251");

	InitializeCriticalSection(&ct);

	HANDLE hk[3];

	int arg = 6;

	hk[0] = CreateThread(NULL, 0, InvokeThreadIncrement, &arg, 0, 0);
	hk[1] = CreateThread(NULL, 0, InvokeThreadIncrement, &arg, 0, 0);
	hk[2] = CreateThread(NULL, 0, InvokeThreadIncrement, &arg, 0, 0);

	WaitForMultipleObjects(3, hk, TRUE, INFINITE);

	printf("%d - наша хуйня", sharedInt);

	return 0;
}