#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <Windows.h>

#define PATH "AnonimChildProc.exe"

HANDLE hRead, hWrite;

int main() 
{
	SECURITY_ATTRIBUTES sa = { sizeof(sa), 0, TRUE };

	BOOL created = CreatePipe(&hRead, &hWrite, &sa, 0);

	if (created)
	{
		STARTUPINFO si;
		PROCESS_INFORMATION pi;
		ZeroMemory(&si, sizeof(si));
		ZeroMemory(&pi, sizeof(pi));

		char* str = calloc(200, 1);

		sprintf(str, "%d %d", hRead, hWrite);

		DWORD bytes;

		

		BOOL createdProc = CreateProcessA(
			PATH,
			str,
			0,
			0,
			TRUE,
			0,
			0,
			0, 
			&si,
			&pi
		);

		WriteFile(hWrite, "лллллллл", 66, &bytes, 0);

		
		return 0;
	}
}