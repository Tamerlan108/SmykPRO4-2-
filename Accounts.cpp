#include "Accounts.hpp"

size_t userSize = 3;
size_t currentId = 0;
std::wstring currentStatus;

extern std::wstring* loginArr = new std::wstring[userSize]{L"admin", L"user1", L"user2"};
extern std::wstring* passArr = new std::wstring[userSize]{ L"admin", L"user1", L"user2" };
extern std::wstring* statusArr = new std::wstring[userSize]{ L"SuperAdmin", L"Admin", L"User" };

extern unsigned int* userId = new unsigned int[userSize] {0, 1, 2};