#ifndef _SERVICEFUNCTIONS_HPP_
#define _SERVICEFUNCTIONS_HPP_

#include <string>
#include <iostream>
#include <Windows.h>
#include <iomanip>

void Getline(std::wstring& str);
bool IsNumber(const std::wstring& str);

inline void Err()
{
	std::wcout << L"Некорректный ввод\n";
	Sleep(1500);
}

template<typename ArrType>
void FillArray(ArrType* dynamicArr, ArrType* staticArr, size_t commonSize)
{
	for (size_t i = 0; i < commonSize; i++)
	{
		dynamicArr[i] = staticArr[i];
	}
}


#endif // !_SERVICEFUNCTIONS_HPP_

