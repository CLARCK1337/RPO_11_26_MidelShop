#include "Account.hpp"

size_t userSize = 3;
std::wstring* loginArr = new std::wstring[userSize]{ L"admin", L"manager", L"seller" };
std::wstring* passArr = new std::wstring[userSize]{ L"admin", L"manager", L"seller" };
std::wstring* statusArr = new std::wstring[userSize]{ L"SuperAdmin", L"Admin", L"User" };
size_t* userIdArr = new size_t[userSize]{ 0, 1, 2 };
double* salesArr = new double[userSize]{};
double* fineArr = new double[userSize]{};

size_t currentId = 0;
std::wstring currentStatus;

size_t minLogin = 4;
size_t maxLogin = 15;
size_t minPass = 8;
size_t maxPass = 20;

bool isSetCreated = false;
std::unordered_set<wchar_t> loginSymbols;
std::unordered_set<wchar_t> passSymbols;

void ChangeAccounts()
{
	std::wstring choose;

	if (!isSetCreated)
	{
		CreateSet();
	}

	while (true)
	{
		system("cls");
		std::wcout << L"\n\n\t\t\t= Редактирование сотрудников =\n\n";
		std::wcout << L"\t1 - Создать новый аккаунт\n";
		std::wcout << L"\t2 - Показать всех сотрудников\n";
		std::wcout << L"\t3 - Изменить пароль\n";
		std::wcout << L"\t4 - Изменить роль\n";
		std::wcout << L"\t5 - Штрафы сотрудников\n";
		std::wcout << L"\t6 - Удалить аккаунт\n";
		std::wcout << L"\t0 - Выход\n";
		std::wcout << L"\n\tВвод: ";
		Getline(choose);

		if (choose == L"1")
		{
			CreateNewAccount();
		}
		else if (choose == L"2")
		{
			ShowUsers(currentStatus == L"SuperAdmin" ? 0 : 1);
			system("pause");
		}
		else if (choose == L"3")
		{
			ChangePass();
		}
		else if (choose == L"4")
		{
			ChangeStatus();
		}
		else if (choose == L"5")
		{
			ChangeFine();
		}
		else if (choose == L"6")
		{
			DeleteAccount();
		}
		else if (choose == L"0")
		{
			std::wcout << L"\n\t= Выход из редактора сотрудников =\n";
			Sleep(1200);
			return;
		}
		else
		{
			Error();
		}
	}
}

void CreateNewAccount()
{
	std::wstring chooseLogin, choosePass, chooseStatus, choose;

	while (true)
	{
		system("cls");
		std::wcout << L"\n\tВведите логин нового сотрудника или \"exit\" для выхода: ";
		Getline(chooseLogin);
		if (IsExit(chooseLogin))
		{
			std::wcout << L"\n\tОтмена создания аккаунта\n";
			Sleep(1200);
			return;
		}
		if (CheckLogin(chooseLogin))
		{
			break;
		}
	}

	while (true)
	{
		std::wcout << L"\n\tВведите пароль нового сотрудника или \"exit\" для выхода: ";
		Getline(choosePass);
		if (IsExit(choosePass))
		{
			std::wcout << L"\n\tОтмена создания аккаунта\n";
			Sleep(1200);
			return;
		}
		if (CheckPass(choosePass))
		{
			break;
		}
	}

	if (currentStatus == L"SuperAdmin")
	{
		while (true)
		{
			std::wcout << L"\n\tВыберите роль:\n\t1 - Продавец (User)\n\t2 - Администратор (Admin)\n\n\tВвод: ";
			Getline(choose);
			if (choose == L"1")
			{
				chooseStatus = L"User";
				break;
			}
			else if (choose == L"2")
			{
				chooseStatus = L"Admin";
				break;
			}
			else
			{
				Error();
			}
		}
	}
	else
	{
		chooseStatus = L"User";
	}

	system("cls");
	std::wcout << L"\n\tЛогин: " << chooseLogin << L"\n";
	std::wcout << L"\tПароль: " << choosePass << L"\n";
	std::wcout << L"\tРоль: " << chooseStatus << L"\n";

	if (Confirm())
	{
		Loading(L"Создание аккаунта");
		ArrPushBack(loginArr, userSize);
		ArrPushBack(passArr, userSize);
		ArrPushBack(statusArr, userSize);
		ArrPushBack(userIdArr, userSize);
		ArrPushBack(salesArr, userSize);
		ArrPushBack(fineArr, userSize);
		userSize++;
		loginArr[userSize - 1] = chooseLogin;
		passArr[userSize - 1] = choosePass;
		statusArr[userSize - 1] = chooseStatus;
		userIdArr[userSize - 1] = userSize - 1;
		salesArr[userSize - 1] = 0.0;
		fineArr[userSize - 1] = 0.0;
		std::wcout << L"\n\n\tАккаунт успешно создан\n";
	}
	else
	{
		std::wcout << L"\n\tОтмена создания аккаунта\n";
	}
	Sleep(1200);
}

void ShowUsers(int mode)
{
	size_t start = mode == 0 ? 0 : 1;

	system("cls");
	std::wcout << L"\n\n\t\t\t= Сотрудники магазина =\n\n";
	std::wcout << L"ID\t" << std::left << std::setw(maxLogin + 2) << L"Логин" << std::setw(maxPass + 2) << L"Пароль"
		<< std::setw(12) << L"Роль" << std::setw(14) << L"Продажи" << L"Штрафы\n\n";

	for (size_t i = start; i < userSize; i++)
	{
		std::wcout << userIdArr[i] << L"\t" << std::left << std::setw(maxLogin + 2) << loginArr[i]
			<< std::setw(maxPass + 2) << passArr[i] << std::setw(12) << statusArr[i]
			<< std::fixed << std::setprecision(2) << std::setw(14) << salesArr[i] << fineArr[i] << L"\n";
	}
	std::wcout << L"\n";
}

int ChooseUserId(bool withSuperAdmin)
{
	std::wstring chooseId;
	int id = 0;
	int minId = withSuperAdmin ? 0 : 1;

	while (true)
	{
		ShowUsers(minId);
		std::wcout << L"\tВведите ID сотрудника или \"exit\" для выхода: ";
		Getline(chooseId);

		if (IsExit(chooseId))
		{
			return -1;
		}
		if (IsNumber(chooseId))
		{
			id = std::stoi(chooseId);
			if (id >= minId && id < (int)userSize)
			{
				return id;
			}
			Error();
		}
	}
}

void ChangePass()
{
	std::wstring newPass, verifyPass;

	while (true)
	{
		int id = ChooseUserId(currentStatus == L"SuperAdmin");
		if (id == -1)
		{
			std::wcout << L"\n\tЗавершение изменения паролей\n";
			Sleep(1200);
			return;
		}
		if (currentStatus == L"Admin" && statusArr[id] == L"Admin" && id != (int)currentId)
		{
			std::wcout << L"\n\tВы не можете менять пароль другому администратору\n";
			Sleep(1500);
			continue;
		}

		std::wcout << L"\n\tВведите новый пароль для " << loginArr[id] << L": ";
		Getline(newPass);
		if (!CheckPass(newPass))
		{
			continue;
		}
		std::wcout << L"\tПовторите пароль: ";
		Getline(verifyPass);
		if (newPass != verifyPass)
		{
			std::wcout << L"\n\tПароли не совпадают!\n";
			Sleep(1500);
			continue;
		}

		if (Confirm())
		{
			passArr[id] = newPass;
			std::wcout << L"\n\tПароль успешно изменён\n";
		}
		else
		{
			std::wcout << L"\n\tОтмена изменения пароля\n";
		}
		Sleep(1200);
	}
}

void ChangeStatus()
{
	std::wstring choose, chooseStatus;

	if (currentStatus != L"SuperAdmin")
	{
		std::wcout << L"\n\tУ вас недостаточно прав\n";
		Sleep(1500);
		return;
	}

	while (true)
	{
		int id = ChooseUserId();
		if (id == -1)
		{
			std::wcout << L"\n\tЗавершение изменения ролей\n";
			Sleep(1200);
			return;
		}

		std::wcout << L"\n\tВыберите новую роль:\n\t1 - Продавец (User)\n\t2 - Администратор (Admin)\n\n\tВвод: ";
		Getline(choose);
		if (choose == L"1")
		{
			chooseStatus = L"User";
		}
		else if (choose == L"2")
		{
			chooseStatus = L"Admin";
		}
		else
		{
			Error();
			continue;
		}

		std::wcout << L"\n\t" << loginArr[id] << L": " << statusArr[id] << L" ---> " << chooseStatus << L"\n";
		if (Confirm())
		{
			statusArr[id] = chooseStatus;
			std::wcout << L"\n\tРоль успешно изменена\n";
		}
		else
		{
			std::wcout << L"\n\tОтмена изменения роли\n";
		}
		Sleep(1200);
	}
}

void ChangeFine()
{
	std::wstring chooseFine;
	double fine = 0;

	while (true)
	{
		int id = ChooseUserId();
		if (id == -1)
		{
			std::wcout << L"\n\tЗавершение работы со штрафами\n";
			Sleep(1200);
			return;
		}
		if (currentStatus == L"Admin" && statusArr[id] == L"Admin")
		{
			std::wcout << L"\n\tВы не можете штрафовать администратора\n";
			Sleep(1500);
			continue;
		}

		std::wcout << L"\n\tВведите сумму штрафа для " << loginArr[id] << L" (0 - снять штрафы): ";
		Getline(chooseFine);
		if (!IsNumber(chooseFine))
		{
			continue;
		}
		fine = std::stod(chooseFine);

		std::wcout << L"\n\tШтраф: " << fineArr[id] << L" ---> " << (fine == 0 ? 0 : fineArr[id] + fine) << L"\n";
		if (Confirm())
		{
			if (fine == 0)
			{
				fineArr[id] = 0;
			}
			else
			{
				fineArr[id] += fine;
			}
			std::wcout << L"\n\tШтраф сохранён\n";
		}
		else
		{
			std::wcout << L"\n\tОтмена\n";
		}
		Sleep(1200);
	}
}

void DeleteAccount()
{
	std::wstring pass;

	while (true)
	{
		if (userSize < 2)
		{
			std::wcout << L"\n\tНет аккаунтов для удаления\n";
			Sleep(1500);
			return;
		}

		int id = ChooseUserId();
		if (id == -1)
		{
			std::wcout << L"\n\tЗавершение удаления аккаунтов\n";
			Sleep(1200);
			return;
		}
		if (id == (int)currentId)
		{
			std::wcout << L"\n\tНельзя удалить свой аккаунт\n";
			Sleep(1500);
			continue;
		}
		if (currentStatus == L"Admin" && statusArr[id] == L"Admin")
		{
			std::wcout << L"\n\tВы не можете удалить другого администратора\n";
			Sleep(1500);
			continue;
		}

		std::wcout << L"\n\tУдалить аккаунт " << loginArr[id] << L"?\n";
		std::wcout << L"\tДля подтверждения введите свой пароль: ";
		Getline(pass);

		if (pass == passArr[currentId])
		{
			Loading(L"Удаление аккаунта");
			ArrDeleteByIndex(loginArr, userSize, id);
			ArrDeleteByIndex(passArr, userSize, id);
			ArrDeleteByIndex(statusArr, userSize, id);
			ArrDeleteByIndex(userIdArr, userSize, id);
			ArrDeleteByIndex(salesArr, userSize, id);
			ArrDeleteByIndex(fineArr, userSize, id);
			userSize--;

			for (size_t i = 0; i < userSize; i++)
			{
				userIdArr[i] = i;
			}
			if (id < (int)currentId)
			{
				currentId--;
			}
			std::wcout << L"\n\n\tАккаунт успешно удалён\n";
		}
		else
		{
			std::wcout << L"\n\tНеверный пароль! Отмена удаления\n";
		}
		Sleep(1200);
	}
}

void CreateSet()
{
	for (wchar_t i = L'0'; i <= L'9'; i++)
	{
		loginSymbols.insert(i);
	}
	for (wchar_t i = L'A'; i <= L'Z'; i++)
	{
		loginSymbols.insert(i);
	}
	for (wchar_t i = L'a'; i <= L'z'; i++)
	{
		loginSymbols.insert(i);
	}
	for (wchar_t i = L'!'; i <= L'~'; i++)
	{
		passSymbols.insert(i);
	}
	isSetCreated = true;
}

bool CheckLogin(const std::wstring& login)
{
	if (login.size() < minLogin || login.size() > maxLogin)
	{
		std::wcout << L"\n\tОшибка длины логина. Допустимо от " << minLogin << L" до " << maxLogin << L" символов\n";
		Sleep(1500);
		return false;
	}

	for (size_t i = 0; i < userSize; i++)
	{
		if (login == loginArr[i])
		{
			std::wcout << L"\n\tТакой логин уже занят\n";
			Sleep(1500);
			return false;
		}
	}

	int letters = 0;
	for (size_t i = 0; i < login.size(); i++)
	{
		if (!loginSymbols.count(login[i]))
		{
			std::wcout << L"\n\tНекорректные символы! Допустимые символы: A-Z, a-z, 0-9\n";
			Sleep(2000);
			return false;
		}
		if (std::iswalpha(login[i]))
		{
			letters++;
		}
	}

	if (letters < 3)
	{
		std::wcout << L"\n\tВ логине должно быть минимум 3 буквы\n";
		Sleep(2000);
		return false;
	}
	return true;
}

bool CheckPass(const std::wstring& pass)
{
	if (pass.size() < minPass || pass.size() > maxPass)
	{
		std::wcout << L"\n\tОшибка длины пароля. Допустимо от " << minPass << L" до " << maxPass << L" символов\n";
		Sleep(1500);
		return false;
	}

	int numbers = 0, lowLetters = 0, capLetters = 0, symbols = 0;

	for (size_t i = 0; i < pass.size(); i++)
	{
		if (!passSymbols.count(pass[i]))
		{
			std::wcout << L"\n\tНекорректные символы! Допустимы латинские буквы, цифры и спецсимволы\n";
			Sleep(2000);
			return false;
		}

		if (pass[i] >= L'0' && pass[i] <= L'9')
		{
			numbers++;
		}
		else if (pass[i] >= L'a' && pass[i] <= L'z')
		{
			lowLetters++;
		}
		else if (pass[i] >= L'A' && pass[i] <= L'Z')
		{
			capLetters++;
		}
		else
		{
			symbols++;
		}
	}

	if (numbers >= 2 && lowLetters >= 4 && capLetters >= 1 && symbols >= 1)
	{
		return true;
	}

	std::wcout << L"\n\tСлабый пароль! Минимальные требования:\n";
	std::wcout << L"\tЦифры - 2\n";
	std::wcout << L"\tМаленькие буквы - 4\n";
	std::wcout << L"\tБольшие буквы - 1\n";
	std::wcout << L"\tСпецсимволы - 1\n";
	Sleep(2500);
	return false;
}
