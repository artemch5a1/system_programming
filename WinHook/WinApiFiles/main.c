#include <stdio.h>
#include <windows.h>


int WINAPI WinMain()
{
	HANDLE file = CreateFileW(
		L"gg.txt",
		GENERIC_READ, 
		0, 
		NULL, 
		OPEN_EXISTING, 
		FILE_ATTRIBUTE_NORMAL, 
		0
	);

	LPCSTR buffer[100];
	
	DWORD bytes;

	ReadFile(file, buffer, 100, &bytes, NULL);

	int num = bytes / sizeof(LPCSTR);

	buffer[num] = L'\0';

	MessageBox(0, buffer, L"Сообщение", 0);
}