#include <stdio.h>
#include <Windows.h>

#define SIZE_BUFFER 140


int main()
{
	system("chcp 1251>nul");

	while (1)
	{
		DWORD size_buffer = SIZE_BUFFER;

		char message[SIZE_BUFFER];

		LPWSTR buffer = (CHAR*)calloc(size_buffer, sizeof(CHAR));

		HANDLE pipe = CreateNamedPipe(
			L"\\\\.\\pipe\\mypipe",
			PIPE_ACCESS_DUPLEX,
			PIPE_TYPE_MESSAGE | PIPE_READMODE_MESSAGE | PIPE_WAIT,
			PIPE_UNLIMITED_INSTANCES,
			size_buffer,
			size_buffer,
			INFINITE,
			NULL);

		BOOL connected = ConnectNamedPipe(pipe, NULL);

		if (connected)
		{
			DWORD bytes;

			BOOL success_read = ReadFile(pipe, buffer, size_buffer, &bytes, NULL);

			if (success_read)
			{
				printf("\nНаш клиент пишет: %s\n", buffer);

				printf("\nНапиште ответ: \n");

				gets(message);

				buffer = &message;

				WriteFile(pipe, buffer, size_buffer, &bytes, NULL);
			}
		}
		else
		{
			printf("ушел клиент");
		}
		
		CloseHandle(pipe);
	}
}