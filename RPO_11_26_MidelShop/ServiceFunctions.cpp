#include "ServiceFunctions.hpp"

void Getline(std::wstring& str)
{
	std::getline(std::wcin, str, L'\n');
}

bool IsNumber(const std::wstring& str)
{
	if (str.size() < 1 || str.size() > 9)
	{
		std::wcout << L"\n\tОшибка длины. Максимум 9-значное число\n";
		Sleep(1500);
		return false;
	}

	for (size_t i = 0; i < str.size(); i++)
	{
		if (!std::iswdigit(str[i]))
		{
			std::wcout << L"\n\tВведённые данные не являются числом\n";
			Sleep(1500);
			return false;
		}
	}
	return true;
}

bool IsExit(const std::wstring& str)
{
	return str == L"exit" || str == L"Exit";
}

bool Confirm()
{
	std::wstring choose;

	while (true)
	{
		std::wcout << L"\n\tПодтвердить?\n\t1 - Да\n\t2 - Нет\n\n\tВвод: ";
		Getline(choose);

		if (choose == L"1")
		{
			return true;
		}
		else if (choose == L"2")
		{
			return false;
		}
		else
		{
			Error();
		}
	}
}

void Loading(const std::wstring& text)
{
	std::wcout << L"\n\t" << text;
	for (size_t i = 0; i < 5; i++)
	{
		Sleep(400);
		std::wcout << L".";
	}
	Sleep(400);
}
