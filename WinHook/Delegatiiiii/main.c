#include <stdio.h>
#include <malloc.h>

typedef int(*InitRule)(int);

int get_kv(int index) 
{
	return index * index;
}

int get_sum(int index)
{
	return index + index;
}

int* InitArray(InitRule rule, int count)
{
	int* array = calloc(count, sizeof(int));

	if (array == 0) return 0;

	for (int i = 0; i < count; i++)
	{
		array[i] = rule(i);
	}

	return array;
}

void PrintArray(int* array, int count) 
{
	for (int i = 0; i < count; i++)
	{
		printf("%d ", array[i]);
	}

	printf("\n\n");
}

int main()
{
	int count = 10;

	int* array = InitArray(get_kv, count);

	int* array2 = InitArray(get_sum, count);

	PrintArray(array, count);

	PrintArray(array2, count);
}