#include <stdio.h>
#include <windows.h>
#include <math.h>


BOOL WINAPI main() 
{
	return TRUE;
}


typedef struct 
{
	float x1;
	float x2;
	float y1;
	float y2;
} Points;

__declspec(dllexport) float GetLength(Points* pnt);
float GetLength(Points* pnt)
{

	float result = sqrt(pow(pnt->x1 - pnt->x2, 2) + pow(pnt->y1 - pnt->y2, 2));

	return result;
}