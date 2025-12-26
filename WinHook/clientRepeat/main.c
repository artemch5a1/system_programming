#include <stdio.h>
#include <Windows.h>

#define SIZE_BUFFER 200

int main()
{
	system("chcp 1251>nul");

	DWORD size_buffer = SIZE_BUFFER;

	char message[SIZE_BUFFER];

	char* buffer = calloc(size_buffer, sizeof(char));

	while (1)
	{
		HANDLE pipe = CreateFile(
			L"\\\\.\\pipe\\mypipe",
			GENERIC_READ | GENERIC_WRITE,
			0,
			NULL,
			OPEN_EXISTING,
			FILE_ATTRIBUTE_NORMAL,
			0);

		DWORD mode = PIPE_READMODE_MESSAGE;

		BOOL isSuccess = SetNamedPipeHandleState(pipe, &mode, NULL, NULL);

		int answerMode = 1;

		if (!isSuccess)
		{
			printf("\nСервер не отвечает\n");
		}
		else 
		{
			if (answerMode == 1)
			{
				printf("\nНапишите серверу: \n");

				DWORD bytes;

				gets(message);

				buffer = &message;

				WriteFile(pipe, buffer, size_buffer, &bytes, NULL);

				answerMode = 0;
			}


			DWORD bytes;
			BOOL successRead = ReadFile(pipe, buffer, size_buffer, &bytes, NULL);

			if (successRead)
			{
				printf("\nСервер говорит: %s\n", buffer);
				answerMode = 1;
			}

		}
		CloseHandle(pipe);
		Sleep(1000);
	}
}