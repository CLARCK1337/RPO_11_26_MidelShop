#include "Storage.hpp"
#include "Account.hpp"

size_t storageSize = 0;
size_t* idArr = nullptr;
std::wstring* nameArr = nullptr;
size_t* countArr = nullptr;
double* priceArr = nullptr;

bool isStorageCreated = false;

size_t maxStorageSize = 300;
size_t currentStorageSize = 0;
double maxPrice = 200000;

void CreateStorage(int mode)
{
	if (mode == 0 && !isStorageCreated)
	{
		const size_t staticSize = 16;

		size_t idArrStatic[staticSize]{ 1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16 };
		std::wstring nameArrStatic[staticSize]
		{
			L"Видеокарта \"Palit\" GeForce RTX 5060 8 ГБ", L"Видеокарта \"Sapphire\" Radeon RX 9060 XT 16 ГБ",
			L"Процессор \"AMD\" Ryzen 5 7500F", L"Процессор \"Intel\" Core i5-14400F",
			L"Материнская плата \"MSI\" B650 GAMING PLUS", L"Оперативная память \"Kingston FURY\" 32 ГБ DDR5",
			L"SSD накопитель \"Samsung\" 990 EVO 1 ТБ", L"Блок питания \"DeepCool\" PK750D 750 Вт",
			L"Кулер для процессора \"ID-COOLING\" SE-224-XTS", L"Корпус \"Zalman\" i3 Neo",
			L"Монитор \"AOC\" 24G2SPU 165 Гц", L"Клавиатура \"Ardor Gaming\" Blade",
			L"Мышь \"Logitech\" G102", L"Наушники \"HyperX\" Cloud III",
			L"Коврик для мыши \"Ardor Gaming\" XL", L"Термопаста \"Arctic\" MX-4 4 г"
		};
		size_t countArrStatic[staticSize]{ 4,3,6,5,4,8,7,5,10,4,3,12,15,6,20,25 };
		double priceArrStatic[staticSize]{ 38999.0,41999.0,12499.0,13999.0,15499.0,9999.0,8499.0,6799.0,
			1899.0,4999.0,14999.0,3299.0,1599.0,8999.0,899.0,699.0 };

		storageSize = staticSize;
		idArr = new size_t[storageSize];
		nameArr = new std::wstring[storageSize];
		countArr = new size_t[storageSize];
		priceArr = new double[storageSize];

		FillArray(idArr, idArrStatic, storageSize);
		FillArray(nameArr, nameArrStatic, storageSize);
		FillArray(countArr, countArrStatic, storageSize);
		FillArray(priceArr, priceArrStatic, storageSize);

		for (size_t i = 0; i < storageSize; i++)
		{
			currentStorageSize += countArr[i];
		}

		isStorageCreated = true;
	}
	else if (mode == 1)
	{

	}
	else
	{
		std::wcout << L"= Склад уже создан! =\n";
	}
}

void ShowStorage(int mode)
{
	std::wstring titles[6]
	{
		L"Склад магазина компьютерных комплектующих", L"Пополнение товаров", L"Списание товаров",
		L"Изменение цены", L"Изменение названия товара", L"Удаление товара"
	};
	if (mode < 0 || mode > 5)
	{
		mode = 0;
	}

	bool showCount = mode == 0 || mode == 1 || mode == 2;
	bool showPrice = mode == 0 || mode == 3;

	system("cls");
	std::wcout << L"\n\n\t\t\t= " << titles[mode] << L" =\n\n\n";

	std::wcout << L"ID\t" << std::left << std::setw(55) << L"Название товара";
	if (showCount)
	{
		std::wcout << L"Кол-во\t";
	}
	if (showPrice)
	{
		std::wcout << L"Цена";
	}
	std::wcout << L"\n\n";

	for (size_t i = 0; i < storageSize; i++)
	{
		std::wcout << idArr[i] << L"\t" << std::left << std::setw(55) << nameArr[i];
		if (showCount)
		{
			std::wcout << countArr[i] << L"\t";
		}
		if (showPrice)
		{
			std::wcout << std::fixed << std::setprecision(2) << priceArr[i];
		}
		std::wcout << L"\n";
	}

	if (showCount)
	{
		std::wcout << L"\n\nЗаполненность склада: " << currentStorageSize << L" из "
			<< maxStorageSize << L"\n";
	}
	std::wcout << L"\n";
}

int ChooseProductId(int mode)
{
	std::wstring chooseId;
	int id = 0;

	while (true)
	{
		ShowStorage(mode);
		std::wcout << L"\tВведите ID товара или \"exit\" для выхода: ";
		Getline(chooseId);

		if (IsExit(chooseId))
		{
			return -1;
		}
		if (IsNumber(chooseId))
		{
			id = std::stoi(chooseId) - 1;
			if (id >= 0 && id < (int)storageSize)
			{
				return id;
			}
			Error();
		}
	}
}

void AddProduct()
{
	std::wstring chooseCount;
	size_t count = 0;

	while (true)
	{
		int id = ChooseProductId(1);
		if (id == -1)
		{
			std::wcout << L"\n\tЗавершение пополнения товаров\n";
			Sleep(1200);
			return;
		}

		std::wcout << L"\tВведите количество для пополнения: ";
		Getline(chooseCount);
		if (!IsNumber(chooseCount))
		{
			continue;
		}

		count = std::stoull(chooseCount);
		if (count < 1 || count > maxStorageSize - currentStorageSize)
		{
			std::wcout << L"\n\tНекорректное количество! Свободных мест на складе: "
				<< maxStorageSize - currentStorageSize << L"\n";
			Sleep(2000);
			continue;
		}

		std::wcout << L"\n\t" << nameArr[id] << L"\t" << countArr[id] << L" ---> " << countArr[id] + count << L"\n";
		if (Confirm())
		{
			countArr[id] += count;
			currentStorageSize += count;
			std::wcout << L"\n\tТовар успешно пополнен\n";
		}
		else
		{
			std::wcout << L"\n\tОтмена пополнения\n";
		}
		Sleep(1200);
	}
}

void RemoveProduct()
{
	std::wstring chooseCount;
	size_t count = 0;

	while (true)
	{
		int id = ChooseProductId(2);
		if (id == -1)
		{
			std::wcout << L"\n\tЗавершение списания товаров\n";
			Sleep(1200);
			return;
		}

		std::wcout << L"\tВведите количество для списания: ";
		Getline(chooseCount);
		if (!IsNumber(chooseCount))
		{
			continue;
		}

		count = std::stoull(chooseCount);
		if (count < 1 || count > countArr[id])
		{
			std::wcout << L"\n\tНекорректное количество! На складе: " << countArr[id] << L" шт.\n";
			Sleep(2000);
			continue;
		}

		std::wcout << L"\n\t" << nameArr[id] << L"\t" << countArr[id] << L" ---> " << countArr[id] - count << L"\n";
		if (Confirm())
		{
			countArr[id] -= count;
			currentStorageSize -= count;
			std::wcout << L"\n\tТовар успешно списан\n";
		}
		else
		{
			std::wcout << L"\n\tОтмена списания\n";
		}
		Sleep(1200);
	}
}

void ChangePrice()
{
	std::wstring choosePrice;
	double price = 0;

	while (true)
	{
		int id = ChooseProductId(3);
		if (id == -1)
		{
			std::wcout << L"\n\tЗавершение изменения цен\n";
			Sleep(1200);
			return;
		}

		std::wcout << L"\tВведите новую цену товара: ";
		Getline(choosePrice);
		if (!IsNumber(choosePrice))
		{
			continue;
		}

		price = std::stod(choosePrice);
		if (price < 1 || price > maxPrice)
		{
			std::wcout << L"\n\tНекорректная цена! Максимальная цена: " << maxPrice << L" рублей\n";
			Sleep(2000);
			continue;
		}

		std::wcout << L"\n\t" << nameArr[id] << L"\t" << priceArr[id] << L" ---> " << price << L"\n";
		if (Confirm())
		{
			priceArr[id] = price;
			std::wcout << L"\n\tЦена успешно изменена\n";
		}
		else
		{
			std::wcout << L"\n\tОтмена изменения цены\n";
		}
		Sleep(1200);
	}
}

void ChangeStorage()
{
	std::wstring choose;

	while (true)
	{
		system("cls");
		std::wcout << L"\n\n\t\t\t= Редактирование склада =\n\n";
		std::wcout << L"\t1 - Добавить новый товар\n";
		std::wcout << L"\t2 - Изменить название товара\n";
		std::wcout << L"\t3 - Удалить товар\n";
		std::wcout << L"\t4 - Изменить лимиты склада\n";
		std::wcout << L"\t0 - Выход\n";
		std::wcout << L"\n\tВвод: ";
		Getline(choose);

		if (choose == L"1")
		{
			AddNewProduct();
		}
		else if ((choose == L"2" || choose == L"3") && storageSize < 1)
		{
			std::wcout << L"\n\t= Склад пуст =\n";
			Sleep(1500);
		}
		else if (choose == L"2")
		{
			ChangeProductName();
		}
		else if (choose == L"3")
		{
			DeleteProduct();
		}
		else if (choose == L"4")
		{
			ChangeStorageLimits();
		}
		else if (choose == L"0")
		{
			std::wcout << L"\n\t= Выход из редактора склада =\n";
			Sleep(1200);
			return;
		}
		else
		{
			Error();
		}
	}
}

void AddNewProduct()
{
	std::wstring chooseName, chooseCount, choosePrice;
	size_t count = 0;
	double price = 0;

	while (true)
	{
		system("cls");
		std::wcout << L"\n\tВведите название нового товара или \"exit\" для выхода: ";
		Getline(chooseName);
		if (IsExit(chooseName))
		{
			std::wcout << L"\n\tОтмена добавления товара\n";
			Sleep(1200);
			return;
		}
		if (chooseName.size() < 3 || chooseName.size() > 50)
		{
			std::wcout << L"\n\tОшибка длины названия. Допустимо от 3 до 50 символов\n";
			Sleep(1500);
			continue;
		}
		if (IsNotSameName(chooseName))
		{
			break;
		}
	}

	while (true)
	{
		std::wcout << L"\n\tВведите количество товара (свободно " << maxStorageSize - currentStorageSize << L"): ";
		Getline(chooseCount);
		if (IsExit(chooseCount))
		{
			std::wcout << L"\n\tОтмена добавления товара\n";
			Sleep(1200);
			return;
		}
		if (IsNumber(chooseCount))
		{
			count = std::stoull(chooseCount);
			if (count <= maxStorageSize - currentStorageSize)
			{
				break;
			}
			std::wcout << L"\n\tНа складе нет столько места!\n";
			Sleep(1500);
		}
	}

	while (true)
	{
		std::wcout << L"\n\tВведите цену товара: ";
		Getline(choosePrice);
		if (IsExit(choosePrice))
		{
			std::wcout << L"\n\tОтмена добавления товара\n";
			Sleep(1200);
			return;
		}
		if (IsNumber(choosePrice))
		{
			price = std::stod(choosePrice);
			if (price >= 1 && price <= maxPrice)
			{
				break;
			}
			std::wcout << L"\n\tНекорректная цена! Максимальная цена: " << maxPrice << L" рублей\n";
			Sleep(1500);
		}
	}

	system("cls");
	std::wcout << L"\n\tНовый товар: " << chooseName << L"\n";
	std::wcout << L"\tКоличество: " << count << L"\n";
	std::wcout << L"\tЦена: " << price << L"\n";

	if (Confirm())
	{
		Loading(L"Добавление товара");
		ArrPushBack(idArr, storageSize);
		ArrPushBack(nameArr, storageSize);
		ArrPushBack(countArr, storageSize);
		ArrPushBack(priceArr, storageSize);
		storageSize++;
		idArr[storageSize - 1] = storageSize;
		nameArr[storageSize - 1] = chooseName;
		countArr[storageSize - 1] = count;
		priceArr[storageSize - 1] = price;
		currentStorageSize += count;
		std::wcout << L"\n\n\tТовар успешно добавлен\n";
	}
	else
	{
		std::wcout << L"\n\tОтмена добавления товара\n";
	}
	Sleep(1200);
}

void ChangeProductName()
{
	std::wstring chooseName;

	while (true)
	{
		int id = ChooseProductId(4);
		if (id == -1)
		{
			std::wcout << L"\n\tЗавершение изменения названий\n";
			Sleep(1200);
			return;
		}

		std::wcout << L"\tВведите новое название товара: ";
		Getline(chooseName);
		if (chooseName.size() < 3 || chooseName.size() > 50)
		{
			std::wcout << L"\n\tОшибка длины названия. Допустимо от 3 до 50 символов\n";
			Sleep(1500);
			continue;
		}
		if (!IsNotSameName(chooseName))
		{
			continue;
		}

		std::wcout << L"\n\t" << nameArr[id] << L" ---> " << chooseName << L"\n";
		if (Confirm())
		{
			nameArr[id] = chooseName;
			std::wcout << L"\n\tНазвание успешно изменено\n";
		}
		else
		{
			std::wcout << L"\n\tОтмена изменения названия\n";
		}
		Sleep(1200);
	}
}

void DeleteProduct()
{
	std::wstring pass;

	while (true)
	{
		if (storageSize < 1)
		{
			std::wcout << L"\n\t= Склад пуст =\n";
			Sleep(1500);
			return;
		}

		int id = ChooseProductId(5);
		if (id == -1)
		{
			std::wcout << L"\n\tЗавершение удаления товаров\n";
			Sleep(1200);
			return;
		}

		std::wcout << L"\n\tУдалить товар: " << nameArr[id] << L"?\n";
		std::wcout << L"\tДля подтверждения введите свой пароль: ";
		Getline(pass);

		if (pass == passArr[currentId])
		{
			Loading(L"Удаление товара");
			currentStorageSize -= countArr[id];
			ArrDeleteByIndex(idArr, storageSize, id);
			ArrDeleteByIndex(nameArr, storageSize, id);
			ArrDeleteByIndex(countArr, storageSize, id);
			ArrDeleteByIndex(priceArr, storageSize, id);
			storageSize--;

			for (size_t i = 0; i < storageSize; i++)
			{
				idArr[i] = i + 1;
			}
			std::wcout << L"\n\n\tТовар успешно удалён\n";
		}
		else
		{
			std::wcout << L"\n\tНеверный пароль! Отмена удаления\n";
		}
		Sleep(1200);
	}
}

void ChangeStorageLimits()
{
	std::wstring choose, chooseValue;

	while (true)
	{
		system("cls");
		std::wcout << L"\n\n\t\t\t= Лимиты склада =\n\n";
		std::wcout << L"\tВместимость склада: " << maxStorageSize << L" (сейчас занято " << currentStorageSize << L")\n";
		std::wcout << L"\tМаксимальная цена товара: " << maxPrice << L"\n\n";
		std::wcout << L"\t1 - Изменить вместимость склада\n";
		std::wcout << L"\t2 - Изменить максимальную цену\n";
		std::wcout << L"\t0 - Выход\n";
		std::wcout << L"\n\tВвод: ";
		Getline(choose);

		if (choose == L"0")
		{
			return;
		}
		else if (choose != L"1" && choose != L"2")
		{
			Error();
			continue;
		}

		std::wcout << L"\n\tВведите новое значение: ";
		Getline(chooseValue);
		if (!IsNumber(chooseValue))
		{
			continue;
		}

		if (choose == L"1")
		{
			size_t newSize = std::stoull(chooseValue);
			if (newSize < currentStorageSize || newSize > 10000)
			{
				std::wcout << L"\n\tВместимость должна быть от " << currentStorageSize << L" до 10000\n";
				Sleep(2000);
			}
			else if (Confirm())
			{
				maxStorageSize = newSize;
				std::wcout << L"\n\tВместимость склада изменена\n";
				Sleep(1200);
			}
		}
		else
		{
			double newPrice = std::stod(chooseValue);
			if (newPrice < 1)
			{
				Error();
			}
			else if (Confirm())
			{
				maxPrice = newPrice;
				std::wcout << L"\n\tМаксимальная цена изменена\n";
				Sleep(1200);
			}
		}
	}
}

bool IsNotSameName(const std::wstring& name)
{
	for (size_t i = 0; i < storageSize; i++)
	{
		if (name == nameArr[i])
		{
			std::wcout << L"\n\tТакой товар уже есть на складе\n";
			Sleep(1500);
			return false;
		}
	}
	return true;
}
