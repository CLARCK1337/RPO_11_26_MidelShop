#include "Sellings.hpp"

size_t checkSize = 0;
size_t* idArrCheck = nullptr;
std::wstring* nameArrCheck = nullptr;
size_t* countArrCheck = nullptr;
double* priceArrCheck = nullptr;
double* totalPriceArrCheck = nullptr;

double cashIncome = 0.0;
double nonCashIncome = 0.0;
double cashBox = 20000.0;

void Selling()
{
	std::wstring chooseId, chooseCount, choose;
	double totalSum = 0.0;
	size_t count = 0;
	int id = 0;

	while (true)
	{
		ShowStorage();
		if (checkSize > 0)
		{
			std::wcout << L"\tВ чеке позиций: " << checkSize << L", сумма: " << totalSum << L"\n\n";
		}
		std::wcout << L"\tВведите ID товара или \"exit\" для завершения покупки: ";
		Getline(chooseId);

		if (IsExit(chooseId))
		{
			if (checkSize == 0)
			{
				std::wcout << L"\n\tВыход без покупки\n";
				Sleep(1200);
				return;
			}

			while (true)
			{
				system("cls");
				PrintCheck(totalSum);
				std::wcout << L"\t1 - Перейти к оплате\n\t2 - Добавить ещё товары\n\t3 - Отменить покупку\n\n\tВвод: ";
				Getline(choose);

				if (choose == L"1")
				{
					if (Payment(totalSum))
					{
						salesArr[currentId] += totalSum;
						CheckArrDeleter();
						std::wcout << L"\n\n\t= Спасибо за покупку! =\n";
						Sleep(2000);
						return;
					}
				}
				else if (choose == L"2")
				{
					break;
				}
				else if (choose == L"3")
				{
					for (size_t i = 0; i < checkSize; i++)
					{
						countArr[idArrCheck[i] - 1] += countArrCheck[i];
						currentStorageSize += countArrCheck[i];
					}
					CheckArrDeleter();
					std::wcout << L"\n\tПокупка отменена, товары возвращены на склад\n";
					Sleep(1500);
					return;
				}
				else
				{
					Error();
				}
			}
			continue;
		}

		if (!IsNumber(chooseId))
		{
			continue;
		}
		id = std::stoi(chooseId) - 1;
		if (id < 0 || id >= (int)storageSize)
		{
			Error();
			continue;
		}
		if (countArr[id] == 0)
		{
			std::wcout << L"\n\tЭтого товара нет в наличии\n";
			Sleep(1500);
			continue;
		}

		std::wcout << L"\tВведите количество (в наличии " << countArr[id] << L"): ";
		Getline(chooseCount);
		if (!IsNumber(chooseCount))
		{
			continue;
		}
		count = std::stoull(chooseCount);
		if (count < 1 || count > countArr[id])
		{
			std::wcout << L"\n\tОшибка количества! В наличии: " << countArr[id] << L"\n";
			Sleep(1500);
			continue;
		}

		int checkId = -1;
		for (size_t i = 0; i < checkSize; i++)
		{
			if (idArrCheck[i] == idArr[id])
			{
				checkId = (int)i;
			}
		}

		if (checkId == -1)
		{
			ArrPushBack(idArrCheck, checkSize);
			ArrPushBack(nameArrCheck, checkSize);
			ArrPushBack(countArrCheck, checkSize);
			ArrPushBack(priceArrCheck, checkSize);
			ArrPushBack(totalPriceArrCheck, checkSize);
			checkSize++;
			idArrCheck[checkSize - 1] = idArr[id];
			nameArrCheck[checkSize - 1] = nameArr[id];
			countArrCheck[checkSize - 1] = count;
			priceArrCheck[checkSize - 1] = priceArr[id];
			totalPriceArrCheck[checkSize - 1] = count * priceArr[id];
		}
		else
		{
			countArrCheck[checkId] += count;
			totalPriceArrCheck[checkId] += count * priceArr[id];
		}

		countArr[id] -= count;
		currentStorageSize -= count;
		totalSum += count * priceArr[id];
		std::wcout << L"\n\tТовар добавлен в чек\n";
		Sleep(800);
	}
}

bool Payment(const double& totalSum)
{
	std::wstring choose, chooseCash;
	double cash = 0.0;

	while (true)
	{
		std::wcout << L"\n\tК оплате: " << totalSum << L"\n";
		std::wcout << L"\tСпособ оплаты:\n\t1 - Наличные\n\t2 - Карта\n\t0 - Назад\n\n\tВвод: ";
		Getline(choose);

		if (choose == L"1")
		{
			std::wcout << L"\n\tВведите сумму наличных: ";
			Getline(chooseCash);
			if (!IsNumber(chooseCash))
			{
				continue;
			}
			cash = std::stod(chooseCash);
			if (cash < totalSum)
			{
				std::wcout << L"\n\tНедостаточно денег! Не хватает " << totalSum - cash << L"\n";
				Sleep(1500);
				continue;
			}
			if (cash - totalSum > cashBox)
			{
				std::wcout << L"\n\tВ кассе нет сдачи! Попробуйте меньшую купюру или карту\n";
				Sleep(1500);
				continue;
			}

			cashBox += totalSum;
			cashIncome += totalSum;
			std::wcout << L"\n\tОплата прошла. Сдача: " << cash - totalSum << L"\n";
			Sleep(1500);
			return true;
		}
		else if (choose == L"2")
		{
			Loading(L"Оплата картой");
			nonCashIncome += totalSum;
			std::wcout << L"\n\tОплата прошла\n";
			Sleep(1000);
			return true;
		}
		else if (choose == L"0")
		{
			return false;
		}
		else
		{
			Error();
		}
	}
}

void PrintCheck(const double& totalSum)
{
	std::wcout << L"\n\n\t\t\t= Чек =\n\n";
	std::wcout << L"#\tID\t" << std::left << std::setw(50) << L"Название товара"
		<< std::setw(12) << L"Цена" << std::setw(8) << L"Кол-во" << L"Сумма\n\n";

	for (size_t i = 0; i < checkSize; i++)
	{
		std::wcout << i + 1 << L"\t" << idArrCheck[i] << L"\t" << std::left << std::setw(50) << nameArrCheck[i]
			<< std::fixed << std::setprecision(2) << std::setw(12) << priceArrCheck[i]
			<< std::setw(8) << countArrCheck[i] << totalPriceArrCheck[i] << L"\n";
	}
	std::wcout << L"\n\tИтого к оплате: " << totalSum << L"\n\n";
}

void CheckArrDeleter()
{
	delete[]idArrCheck;
	delete[]nameArrCheck;
	delete[]countArrCheck;
	delete[]priceArrCheck;
	delete[]totalPriceArrCheck;
	idArrCheck = nullptr;
	nameArrCheck = nullptr;
	countArrCheck = nullptr;
	priceArrCheck = nullptr;
	totalPriceArrCheck = nullptr;
	checkSize = 0;
}

void ShowIncome()
{
	system("cls");
	std::wcout << L"\n\n\t\t\t= Прибыль магазина =\n\n";
	std::wcout << std::fixed << std::setprecision(2);
	std::wcout << L"\tНаличные: " << cashIncome << L"\n";
	std::wcout << L"\tБезналичные: " << nonCashIncome << L"\n";
	std::wcout << L"\tВсего: " << cashIncome + nonCashIncome << L"\n";
	std::wcout << L"\tДенег в кассе: " << cashBox << L"\n\n";

	std::wcout << L"\tПродажи сотрудников:\n";
	for (size_t i = 0; i < userSize; i++)
	{
		std::wcout << L"\t" << std::left << std::setw(maxLogin + 2) << loginArr[i] << salesArr[i];
		if (fineArr[i] > 0)
		{
			std::wcout << L"\t(штраф " << fineArr[i] << L")";
		}
		std::wcout << L"\n";
	}
	std::wcout << L"\n";
	system("pause");
}
