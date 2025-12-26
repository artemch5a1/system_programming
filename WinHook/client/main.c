#include <stdio.h>
#include <windows.h>

#define SIZE_BUFFER 140


int main()
{
	system("chcp 1251>nul");

	while (1)
	{
		DWORD size_buffer = SIZE_BUFFER;

		HANDLE h = CreateFile(
			L"\\\\.\\pipe\\mypipe",
			GENERIC_READ | GENERIC_WRITE,
			0,
			NULL,
			OPEN_EXISTING,
			FILE_ATTRIBUTE_NORMAL,
			0
		);

		DWORD mode = PIPE_READMODE_MESSAGE;

		BOOL is_success = SetNamedPipeHandleState(h, &mode, NULL, NULL);

		int isAnswerMode = 1;

		char message[SIZE_BUFFER];

		LPWSTR buffer = (CHAR*)calloc(size_buffer, sizeof(CHAR));

		if (!is_success)
		{
			printf("Сервер не отвечает");
		}
		else
		{
			if (isAnswerMode)
			{
				printf("\nНапишите запрос серверу: \n");

				gets(message);

				buffer = &message;

				DWORD bytes;

				WriteFile(h, buffer, size_buffer, &bytes, 0);
			}

			DWORD bytes;
			BOOL success_read = ReadFile(h, buffer, size_buffer, &bytes, 0);
			if (success_read)
			{
				printf("\nА сервер и говорит:  %s\n", buffer);

			}

		}

		CloseHandle(h);
		Sleep(1000);
	}
}