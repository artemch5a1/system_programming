#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <malloc.h>
#include <windows.h>




char* double_to_string(double value)
{
	int pos = 0;
	char* buffer = malloc(64);

	if (buffer == 0) return NULL;

	if (value < 0)
	{
		buffer[pos++] = '-';
		value = -value;
	}

	long long integer_part = (long long)value;

	double drobpart = value - integer_part;

	if (integer_part == 0)
	{
		buffer[pos++] = '0';
	}
	else
	{
		char integer_reverse[64];
		int n = 0;

		while (integer_part > 0)
		{
			integer_reverse[n++] = (char)('0' + integer_part % 10);
			integer_part /= 10;
		}

		while (n > 0)
		{
			buffer[pos++] = integer_reverse[--n];
		}
	}

	buffer[pos++] = ',';

	for (int i = 0; i < 5; i++)
	{
		drobpart *= 10;

		buffer[pos++] = (char)('0' + (int)drobpart);

		drobpart -= (int)(drobpart);
	}

	buffer = realloc(buffer, pos);

	if (buffer == 0) return NULL;

	buffer[pos] = '\0';

	return buffer;
}

double string_to_double(LPWSTR value)
{
	int znak = 1;

	int pos = 0;

	double result = 0;

	double drobPart = 0;

	int isDrobPart = 0;

	if (value[0] == L'-')
	{
		pos++;
		znak = -znak;
	}

	for (int i = pos; value[i] != '\0'; i++)
	{
		if (value[i] > L'0' && value[i] < L'9')
		{
			int num = (value[i] - (int)'0');

			if (isDrobPart == 0)
			{
				result = result * 10 + num;
			}
			else
			{
				drobPart = drobPart * 10 + num;
			}
		}
		else if (value[i] == L',' || value[i] == L'.')
		{
			isDrobPart = 1;
		}
		else
		{
			return 0;
		}
	}

	if (drobPart > 0)
	{
		while (drobPart > 1)
		{
			drobPart /= 10;
		}

		result += drobPart;
	}

	return result;
}

char* concatString(char* str1, char* str2)
{
	int count = 200;

	int pos = 0;

	char* buffer = malloc(count);

	if (buffer == 0) return NULL;

	for (int i = 0; str1[i] != '\0'; i++)
	{
		buffer[pos++] = str1[i];

		if (pos == count)
		{
			buffer = realloc(buffer, ++count);
		}
	}

	for (int i = 0; str2[i] != '\0'; i++)
	{
		buffer[pos++] = str2[i];

		if (pos == count)
		{
			buffer = realloc(buffer, ++count);
		}
	}

	buffer = realloc(buffer, pos);

	buffer[pos] = '\0';

	return buffer;
}


int main()
{
	system("chcp 1251>nul");

	printf("%s\n\n", double_to_string(12.54));

	printf("%lf\n\n", string_to_double(L"125.54"));

	printf("%s", concatString("Привет, ", "мир!"));
}