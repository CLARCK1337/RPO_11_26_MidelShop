#ifndef _ACCOUNT_HPP_
#define _ACCOUNT_HPP_

#include "ServiceFunctions.hpp"

extern size_t userSize;
extern std::wstring* loginArr;
extern std::wstring* passArr;
extern std::wstring* statusArr;
extern size_t* userIdArr;
extern double* salesArr;
extern double* fineArr;

extern size_t currentId;
extern std::wstring currentStatus;

extern size_t minLogin;
extern size_t maxLogin;
extern size_t minPass;
extern size_t maxPass;

extern bool isSetCreated;
extern std::unordered_set<wchar_t> loginSymbols;
extern std::unordered_set<wchar_t> passSymbols;

void ChangeAccounts();
void CreateNewAccount();
void ShowUsers(int mode = 0);
int ChooseUserId(bool withSuperAdmin = false);
void ChangePass();
void ChangeStatus();
void ChangeFine();
void DeleteAccount();

void CreateSet();
bool CheckLogin(const std::wstring& login);
bool CheckPass(const std::wstring& pass);

#endif // !_ACCOUNT_HPP_
