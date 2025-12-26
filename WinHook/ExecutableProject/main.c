#include <stdio.h>
#include <windows.h>



typedef struct
{
	float x1;
	float x2;
	float y1;
	float y2;
} Points;


typedef float(*FunGetWidth)(Points* pnt);


int main() 
{
	system("chcp 1251");

	HINSTANCE h = LoadLibrary(L"Library.dll");

	FunGetWidth getWidth = GetProcAddress(h, "GetLength");

	Points pnt = {1, 2, 2, 2};

	printf("%lf - длинна", getWidth(&pnt));

	FreeLibrary(h);

	return 0;
}