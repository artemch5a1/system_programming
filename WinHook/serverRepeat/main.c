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

			BOOL successRead = ReadFile(pipe, buffer, size_buffer, &bytes, NULL);

			if (successRead)
			{
				printf("\nКлиент говорит: %s\n", buffer);

				printf("\nОтветьте клиенту:  \n");

				gets(message);

				buffer = &message;

				WriteFile(pipe, buffer, size_buffer, &bytes, NULL);
			}
		}
		else
		{
			printf("\nклиент ушел\n");
		}

		CloseHandle(pipe);
	}
}