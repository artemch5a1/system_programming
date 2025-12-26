#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <malloc.h>
#include <windows.h>


typedef struct
{
	int left;
	int right;
	int center;
} CountMouse;

CountMouse countMouse;


void SayCount(char* message, int count) 
{
	char buffer[200];

	sprintf(buffer, "%s нажата %d раз", message, count);

	MessageBoxA(0, buffer, "Сообщение", 0);
}

LRESULT CALLBACK HookProc(int code, WPARAM wp, LPARAM lp)
{
	switch (wp)
	{
	case WM_LBUTTONDOWN:
		countMouse.left++;
		SayCount("Левая кнопка мышки", countMouse.left);
		break;

	case WM_RBUTTONDOWN:
		countMouse.right++;
		SayCount("Правая кнопка мышки", countMouse.right);
		break;

	case WM_MBUTTONDOWN:
		countMouse.center++;
		SayCount("Центр кнопка мышки", countMouse.center);
		break;


	default:
		break;
	}

	return CallNextHookEx(0, code, wp, lp);
}


int main() 
{
	system("chcp 1251");

	HHOOK ourHook = SetWindowsHookExA(WH_MOUSE_LL, HookProc, 0, 0);

	MSG msg = { 0 };

	while (GetMessageA(&msg, NULL, 0, 0)) 
	{
		TranslateMessage(&msg);
		DispatchMessage(&msg);
	}

	UnhookWindowsHookEx(ourHook);

	return 0;
}