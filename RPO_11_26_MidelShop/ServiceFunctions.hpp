#ifndef _SERVICEFUNCTIONS_HPP_
#define _SERVICEFUNCTIONS_HPP_

#include <Windows.h>
#include <string>
#include <iostream>
#include <iomanip>
#include <cwctype>
#include <unordered_set>

void Getline(std::wstring& str);
bool IsNumber(const std::wstring& str);
bool IsExit(const std::wstring& str);
bool Confirm();
void Loading(const std::wstring& text);

inline void Error()
{
	std::wcout << L"\n\t\t= Неверный ввод! =\n\n";
	Sleep(1500);
}

template <class ArrType>
void FillArray(ArrType* dynamicArr, ArrType* staticArr, size_t size)
{
	for (size_t i = 0; i < size; i++)
	{
		dynamicArr[i] = staticArr[i];
	}
}

template <class ArrType>
void ArrPushBack(ArrType*& arr, size_t arrSize)
{
	ArrType* temp = new ArrType[arrSize + 1];
	for (size_t i = 0; i < arrSize; i++)
	{
		temp[i] = arr[i];
	}
	delete[]arr;
	arr = temp;
}

template <class ArrType>
void ArrDeleteByIndex(ArrType*& arr, size_t arrSize, int index)
{
	ArrType* temp = new ArrType[arrSize - 1];
	for (size_t i = 0, j = 0; i < arrSize; i++)
	{
		if ((int)i != index)
		{
			temp[j] = arr[i];
			j++;
		}
	}
	delete[]arr;
	arr = temp;
}

#endif // !_SERVICEFUNCTIONS_HPP_
