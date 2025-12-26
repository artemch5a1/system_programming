#include <stdio.h>
#include <stdlib.h>
#include <windows.h>


char* read_from_file(HANDLE h)
{
	char* buffer = calloc(500, sizeof(char));

	DWORD count = 0;

	int successRead = ReadFile(
		h,
		buffer,
		500,
		&count,
		NULL
	);

	if (successRead == 0) return 0;

	buffer = realloc(buffer, count * sizeof(char));

	buffer[count] = '\n';

	return buffer;
}


void write_in_file(char* buffer)
{
	HANDLE h = CreateFileA(
		"output.txt",
		GENERIC_WRITE,
		0,
		NULL,
		CREATE_ALWAYS,
		FILE_ATTRIBUTE_NORMAL, 
		0
	);

	DWORD count = 0;

	int successRead = WriteFile(
		h,
		buffer,
		strlen(buffer),
		&count,
		NULL
	);
}


int main()
{
	system("chcp 1251>nul");

	if (GetFileAttributesA("input.txt") == INVALID_FILE_ATTRIBUTES) 
	{
		printf("Файла нет");
		return -1;
	}

	HANDLE h = CreateFileA(
		"input.txt",
		GENERIC_READ,
		0,
		NULL,
		OPEN_EXISTING,
		FILE_ATTRIBUTE_NORMAL,
		0
	);

	char* buffer = read_from_file(h);

	if (buffer == 0) 
	{
		printf("Файла не считан");
		return -1;
	}

	printf(buffer);

	write_in_file(buffer);
}