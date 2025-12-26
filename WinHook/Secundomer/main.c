#include <stdio.h>
#include <windows.h>
#include <stdio.h>

typedef struct
{
	int seconds;
	int hour;
	int minutes;
} Secund;

Secund secund;

CRITICAL_SECTION ct;

HANDLE hk[2];

DWORD WINAPI ExecuteSecundomer(void* arg) 
{
	while (1)
	{
		EnterCriticalSection(&ct);
		secund.seconds++;

		if (secund.seconds > 59)
		{
			secund.seconds = 0;
			secund.minutes++;
		}

		if (secund.minutes > 59)
		{
			secund.minutes = 0;
			secund.hour++;
		}

		Sleep(1000);
		LeaveCriticalSection(&ct);
	}
}

DWORD WINAPI ControlSecundomer() 
{
	printf("0 - запуск секундомера\n");
	printf("1 - остановить секундомер\n");
	printf("2 - показать секундомер\n");
	printf("3 - сбросить секундомер\n");
	printf("4 - возобновить секундомер\n");
	printf("5 - завершить программу\n");

	while (1)
	{
		int userCase = 0;

		scanf_s("%d", &userCase);

		switch (userCase)
		{
		case 0:
			ResumeThread(hk[0]);
			break;

		case 1:
			SuspendThread(hk[0]);
			break;

		case 2:
			printf("%d : %d : %d\n", secund.hour, secund.minutes, secund.seconds);
			break;

		case 3:
			SuspendThread(hk[0]);
			secund.hour = 0;
			secund.minutes = 0;
			secund.seconds = 0;
			break;

		case 4:
			ResumeThread(hk[0]);
			break;

		case 5:
			TerminateThread(hk[0], 0);
			ExitThread(0);
			break;

		default:
			break;
		}
	}
}


int main()
{
	system("chcp 1251>nul");

	InitializeCriticalSection(&ct);

	hk[0] = CreateThread(0, 0, ExecuteSecundomer,0, CREATE_SUSPENDED, 0);

	hk[1] = CreateThread(0, 0, ControlSecundomer, 0, 0, 0);

	WaitForMultipleObjects(2, hk, TRUE, INFINITE);
	CloseHandle(hk[0]);
	CloseHandle(hk[1]);
	return 0;
}