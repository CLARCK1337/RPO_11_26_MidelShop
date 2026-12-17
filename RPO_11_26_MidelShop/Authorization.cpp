#include "Authorization.hpp"

void Start()
{
	CreateStorage();

	while (true)
	{
		if (Login())
		{
			if (currentStatus == L"SuperAdmin")
			{
				SuperAdminMenu();
			}
			else if (currentStatus == L"Admin")
			{
				AdminMenu();
			}
			else if (currentStatus == L"User")
			{
				UserMenu();
			}
		}
		else
		{
			system("cls");
			std::wcout << L"\n\n\n\t\t\t= Всего доброго! =\n\n\n";
			Sleep(1500);
			return;
		}
	}
}

bool Login()
{
	std::wstring login, pass;

	while (true)
	{
		system("cls");
		std::wcout << L"\n\n\t= Добро пожаловать! =\n\n\t\t-={ КОМПЬЮТЕРНЫЙ МАГАЗИН }=-\n\t\t(Компьютерные комплектующие)\n\n\n";
		std::wcout << L"\tВведите логин или \"exit\" для выхода: ";
		Getline(login);

		if (IsExit(login))
		{
			return false;
		}

		std::wcout << L"\tВведите пароль: ";
		Getline(pass);

		for (size_t i = 0; i < userSize; i++)
		{
			if (login == loginArr[i] && pass == passArr[i])
			{
				currentId = i;
				currentStatus = statusArr[i];
				std::wcout << L"\n\t= Добро пожаловать, " << loginArr[i] << L"! =\n";
				std::wcout << L"\t= Ваш уровень доступа: " << statusArr[i] << L" =\n";
				Sleep(1500);
				return true;
			}
		}

		std::wcout << L"\n\tНеверный логин или пароль! Повторите попытку\n";
		Sleep(2000);
	}
}

void SuperAdminMenu()
{
	std::wstring choose;

	while (true)
	{
		system("cls");
		std::wcout << L"\n\n\t\t-={ КОМПЬЮТЕРНЫЙ МАГАЗИН }=-  |  " << loginArr[currentId] << L" (SuperAdmin)\n";
		std::wcout << L"\n\t1 - Начать продажу";
		std::wcout << L"\n\t2 - Показать склад";
		std::wcout << L"\n\t3 - Пополнить товары";
		std::wcout << L"\n\t4 - Списать товары";
		std::wcout << L"\n\t5 - Изменить цены";
		std::wcout << L"\n\t6 - Редактировать склад";
		std::wcout << L"\n\t7 - Редактировать сотрудников";
		std::wcout << L"\n\t8 - Показать прибыль";
		std::wcout << L"\n\t0 - Выйти из аккаунта";
		std::wcout << L"\n\n\tВвод: ";
		Getline(choose);

		if ((choose == L"1" || choose == L"2" || choose == L"3" || choose == L"4" || choose == L"5") && storageSize < 1)
		{
			std::wcout << L"\n\t= Склад пуст =\n";
			Sleep(1500);
		}
		else if (choose == L"1")
		{
			Selling();
		}
		else if (choose == L"2")
		{
			ShowStorage();
			system("pause");
		}
		else if (choose == L"3")
		{
			AddProduct();
		}
		else if (choose == L"4")
		{
			RemoveProduct();
		}
		else if (choose == L"5")
		{
			ChangePrice();
		}
		else if (choose == L"6")
		{
			ChangeStorage();
		}
		else if (choose == L"7")
		{
			ChangeAccounts();
		}
		else if (choose == L"8")
		{
			ShowIncome();
		}
		else if (choose == L"0")
		{
			return;
		}
		else
		{
			Error();
		}
	}
}

void AdminMenu()
{
	std::wstring choose;

	while (true)
	{
		system("cls");
		std::wcout << L"\n\n\t\t-={ КОМПЬЮТЕРНЫЙ МАГАЗИН }=-  |  " << loginArr[currentId] << L" (Admin)\n";
		std::wcout << L"\n\t1 - Начать продажу";
		std::wcout << L"\n\t2 - Показать склад";
		std::wcout << L"\n\t3 - Пополнить товары";
		std::wcout << L"\n\t4 - Списать товары";
		std::wcout << L"\n\t5 - Редактировать сотрудников";
		std::wcout << L"\n\t6 - Показать прибыль";
		std::wcout << L"\n\t0 - Выйти из аккаунта";
		std::wcout << L"\n\n\tВвод: ";
		Getline(choose);

		if ((choose == L"1" || choose == L"2" || choose == L"3" || choose == L"4") && storageSize < 1)
		{
			std::wcout << L"\n\t= Склад пуст =\n";
			Sleep(1500);
		}
		else if (choose == L"1")
		{
			Selling();
		}
		else if (choose == L"2")
		{
			ShowStorage();
			system("pause");
		}
		else if (choose == L"3")
		{
			AddProduct();
		}
		else if (choose == L"4")
		{
			RemoveProduct();
		}
		else if (choose == L"5")
		{
			ChangeAccounts();
		}
		else if (choose == L"6")
		{
			ShowIncome();
		}
		else if (choose == L"0")
		{
			return;
		}
		else
		{
			Error();
		}
	}
}

void UserMenu()
{
	std::wstring choose;

	while (true)
	{
		system("cls");
		std::wcout << L"\n\n\t\t-={ КОМПЬЮТЕРНЫЙ МАГАЗИН }=-  |  " << loginArr[currentId] << L" (User)\n";
		std::wcout << L"\n\t1 - Начать продажу";
		std::wcout << L"\n\t2 - Показать склад";
		std::wcout << L"\n\t0 - Выйти из аккаунта";
		std::wcout << L"\n\n\tВвод: ";
		Getline(choose);

		if ((choose == L"1" || choose == L"2") && storageSize < 1)
		{
			std::wcout << L"\n\t= Склад пуст =\n";
			Sleep(1500);
		}
		else if (choose == L"1")
		{
			Selling();
		}
		else if (choose == L"2")
		{
			ShowStorage();
			system("pause");
		}
		else if (choose == L"0")
		{
			return;
		}
		else
		{
			Error();
		}
	}
}
