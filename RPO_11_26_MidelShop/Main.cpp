#include "Authorization.hpp"
#include <io.h>
#include <fcntl.h>

int main()
{
	_setmode(_fileno(stdin), _O_U16TEXT);
	_setmode(_fileno(stdout), _O_U16TEXT);

	Start();

	delete[]loginArr;
	delete[]passArr;
	delete[]statusArr;
	delete[]userIdArr;
	delete[]salesArr;
	delete[]fineArr;

	if (isStorageCreated)
	{
		delete[]idArr;
		delete[]nameArr;
		delete[]countArr;
		delete[]priceArr;
	}

	CheckArrDeleter();

	return 0;
}

/*
	аккаунты: супер админ (владелец), администратор, продавец
	авторизация: вход по логину и паролю, меню для каждой роли
	склад: товары, пополнение, списание, цены, редактирование
	продажи: чек, оплата наличными или картой, прибыль

			Магазин компьютерных комплектующих
*/
