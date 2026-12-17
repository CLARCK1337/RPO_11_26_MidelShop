#ifndef _SELLINGS_HPP_
#define _SELLINGS_HPP_

#include "Storage.hpp"
#include "Account.hpp"

extern size_t checkSize;
extern size_t* idArrCheck;
extern std::wstring* nameArrCheck;
extern size_t* countArrCheck;
extern double* priceArrCheck;
extern double* totalPriceArrCheck;

extern double cashIncome;
extern double nonCashIncome;
extern double cashBox;

void Selling();
bool Payment(const double& totalSum);
void PrintCheck(const double& totalSum);
void CheckArrDeleter();
void ShowIncome();

#endif // !_SELLINGS_HPP_
