#include <stdio.h>
int main()
{
	char* path = "s.bin";

	FILE* file = fopen(path, "wb");

	double a = 156.8;

	fwrite(&a, sizeof(double), 1, file);

	fclose(file);

	FILE* file2 = fopen(path, "rb");

	double b = 0;

	fread(&b, sizeof(double), 1, file2);

	fclose(file2);

	printf("%lf", b);
}