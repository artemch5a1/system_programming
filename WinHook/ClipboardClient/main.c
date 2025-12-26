#include <stdio.h>
#include <windows.h>

static void PrintMessageBoxFromClipboard()
{
	OpenClipboard(0);

	char* h = GetClipboardData(CF_UNICODETEXT);

	if (!h) return;

	MessageBoxW(0, h, L"Вот так то", 0);

	CloseClipboard();
}

int main()
{
	PrintMessageBoxFromClipboard();
}