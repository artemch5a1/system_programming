#include <stdio.h>
#include <windows.h>


void WriteInClipboard(LPWSTR buffer)
{
	size_t len = wcslen(buffer) * sizeof(LPWSTR);

	HGLOBAL h = GlobalAlloc(GMEM_MOVEABLE, len);

	memcpy(GlobalLock(h), buffer, len);

	GlobalUnlock(h);

	OpenClipboard(0);
	EmptyClipboard();
	SetClipboardData(CF_UNICODETEXT, h);
	CloseClipboard();
}

void ReadFromClipboard() 
{
	OpenClipboard(0);

	LPWSTR buffer = GetClipboardData(CF_UNICODETEXT);

	MessageBoxA(0, buffer, "Сообщение", 0);
}

int main()
{
	WriteInClipboard("Хуй хуй жопа");
	ReadFromClipboard();
}