#ifndef _AUTHORIZATION_HPP_
#define _AUTHORIZATION_HPP_

#include "Storage.hpp"
#include "Account.hpp"
#include "Sellings.hpp"

void Start();
bool Login();

void SuperAdminMenu();
void AdminMenu();
void UserMenu();

#endif // !_AUTHORIZATION_HPP_
