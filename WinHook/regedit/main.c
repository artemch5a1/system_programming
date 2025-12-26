#include <Windows.h>
#include <stdio.h>


int main()
{
	system("chcp 1251>nul");

	char* count = "1251";

	HKEY hkey;

	if (RegOpenKeyA(HKEY_CURRENT_USER, 0, &hkey) == ERROR_SUCCESS)
	{
		if (RegSetValueExA(hkey, "параметра", 0, REG_SZ, count, sizeof(DWORD)) == ERROR_SUCCESS)
		{
			DWORD type; char* buffer = calloc(20, 1); DWORD len;

			if (RegGetValueA(hkey, 0, "параметра", RRF_RT_REG_SZ, &type, buffer, &len) == ERROR_SUCCESS)
			{
				printf("%s", buffer);
			}
		}
	}

	RegCloseKey(hkey);
}