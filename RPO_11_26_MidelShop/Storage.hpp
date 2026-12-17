#ifndef _STORAGE_HPP_
#define _STORAGE_HPP_

#include "ServiceFunctions.hpp"

extern size_t storageSize;
extern size_t* idArr;
extern std::wstring* nameArr;
extern size_t* countArr;
extern double* priceArr;

extern bool isStorageCreated;

extern size_t maxStorageSize;
extern size_t currentStorageSize;
extern double maxPrice;

void CreateStorage(int mode = 0);
void ShowStorage(int mode = 0);
int ChooseProductId(int mode);
void AddProduct();
void RemoveProduct();
void ChangePrice();
void ChangeStorage();
void AddNewProduct();
void ChangeProductName();
void DeleteProduct();
void ChangeStorageLimits();
bool IsNotSameName(const std::wstring& name);

#endif // !_STORAGE_HPP_
