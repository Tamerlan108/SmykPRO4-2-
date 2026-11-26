#include "Accounts.hpp"

size_t userSize = 3;
size_t currentId = 0;
std::wstring currentStatus;

extern std::wstring* loginArr = new std::wstring[userSize]{L"admin", L"user1", L"user2"};
extern std::wstring* passArr = new std::wstring[userSize]{ L"admin", L"user1", L"user2" };
extern std::wstring* statusArr = new std::wstring[userSize]{ L"SuperAdmin", L"Admin", L"User" };

size_t* userId = new size_t[userSize] {0, 1, 2};
double* salesArr = new double[userSize] {};
double* fineArr = new double[userSize] {};

size_t maxLogin = 12;
size_t minLogin = 4;
size_t maxPass = 16;
size_t minPass = 8;

bool isSetCreated = false;

std::unordered_set<wchar_t> loginSymblos;
std::unordered_set<wchar_t> passSymblos;

void ShowUsers(int mode)
{
	if (mode == 0)
	{
		system("cls");

		std::wcout << L"ID\t" << std::left << std::setw(maxLogin) << L"Логин\t" << std::setw(maxPass) << L"Пароль\t" << std::setw(statusArr[0].size() + 2) << L"Роль\t" << L"Продажи\t\t" << "Штрафы\n\n";
		// закончили тут

		std::wcout << L"\n\n";
		system("pause");
	}
}

void ChangeAccounts()
{
	if (!isSetCreated)
	{
		CreateSet();
	}
	std::wstring choose;
	while (true)
	{
		system("cls");
		std::wcout << L"\n\n\n\t\t\tРедактор учетных записей\n\n\t\t\t\"Подтерись у Тимура\"\n\n\n";
		std::wcout << L"1 - Создать новый аккаунт\n";
		std::wcout << L"2 - Показать всех сотрудников\n";
		std::wcout << L"3 - Изменить пароль\n";
		std::wcout << L"4 - Изменить уровни доступа\n";
		std::wcout << L"5 - Редактировать премии и штрафы сотрудников\n";
		std::wcout << L"6 - Удалить аккаунт\n";
		std::wcout << L"0 - Выход\n\n";
		Getline(choose);

		if (choose == L"1")
		{
			CreateNewAccount();
		}
		else if (choose == L"2")
		{
			ShowUsers();
		}
		else if (choose == L"3")
		{
			
		}
		else if (choose == L"4")
		{
			
		}
		else if (choose == L"5")
		{

		}
		else if (choose == L"6")
		{

		}
		else if (choose == L"0")
		{
			std::wcout << L"Выход из редактора учётных записей\n\n";
			Sleep(1500);
			break;
		}
		else
		{
			Err();
		}
	}
}

void CreateNewAccount()
{
	std::wstring chooseLogin, choosePass, chooseStatus, choose;

	while (true)
	{
		while (true)
		{
			system("cls");
			std::wcout << L"Введите логин для нового пользователя или \"exit\" для выхода: ";
			Getline(chooseLogin);
			if (chooseLogin == L"exit" || chooseLogin == L"Exit")
			{
				std::wcout << L"Отмена создания учетной записи\n\n";
				Sleep(1500);
				return;
			}

			if (CheckLogin(chooseLogin))
			{
				break; 
			}

		}

		while (true)
		{
			system("cls");
			std::wcout << L"Введите пароль для нового пользователя или \"exit\" для выхода: ";
			Getline(choosePass);
			if (choosePass == L"exit" || choosePass == L"Exit")
			{
				std::wcout << L"Отмена создания учетной записи\n\n";
				Sleep(1500);
				return;
			}

			if (CheckLogin(choosePass))
			{
				break;
			}

		}

		while (true)
		{
			system("cls");
			std::wcout << L"Введите роль для нового пользователя или \"exit\" для выхода: ";
			std::wcout << L"1 - Сотрудник";
			std::wcout << L"2 - Администратор";
			std::wcout << L"Ввод: ";
			Getline(choose);
			if (choose == L"exit" || choose == L"Exit")
			{
				std::wcout << L"Отмена создания учетной записи\n\n";
				Sleep(1500);
				return;
			}
			if (choose == L"1")
			{
				chooseStatus = L"User";
				break;
			}
			else if(choose == L"2")
			{
				std::wcout << L"Для подтверждения введите пароль Супер Администратора: ";
				Getline(choose);
				if (choose == passArr[0])
				{
					chooseStatus = L"Admin";
					break;
				}
			}

			if (CheckLogin(choose))
			{
				Err();
			}

		}

		while (true)
		{
			system("cls");
			std::wcout << L"Логин: " << chooseLogin << L"\n";
			std::wcout << L"Пароль: " << choosePass << L"\n";
			std::wcout << L"Роль: " << chooseStatus << L"\n";
			std::wcout << L"Потвердить?\n1 - Да\n2 - Отмена\n\nВвод: ";
			Getline(choose);
			if (choose == L"1")
			{
				std::wcout << L"Создание аккаунта";
				for (size_t i = 0; i < 3; i++)
				{
					Sleep(650);
					std::wcout << L" .";
				}
				Sleep(650);

				ArrPushBack(userId, userSize);
				ArrPushBack(loginArr, userSize);
				ArrPushBack(passArr, userSize);
				ArrPushBack(statusArr, userSize);
				ArrPushBack(fineArr, userSize);
				ArrPushBack(salesArr, userSize);
				userSize++;

				userId[userSize - 1] = userSize - 1;
				loginArr[userSize - 1] = chooseLogin;
				passArr[userSize - 1] = choosePass;
				statusArr[userSize - 1] = chooseStatus;
				fineArr[userSize - 1] = 0.0;
				salesArr[userSize - 1] = 0.0;

				std::wcout << L"\n\n Учетная запись создана\n\n";
				Sleep(1500);
				break;

			}
			else if (choose == L"2")
			{
				std::wcout << L"Отмена создания учетной записи\n";
				Sleep(1600);
				break;
			}
			else
			{
				Err();
			}
		}
	}
}

bool CheckLogin(const std::wstring& login)
{
	if (login.size() < minLogin || login.size() > maxLogin)
	{
		std::wcout << L"Ошибка длины логина! Допустимо от " << minLogin << L" до " << maxLogin << L"символов\n\n";
		Sleep(1500);
		return false;
	}
	if (!IsNotSame(login, loginArr, userSize))
	{
		std::wcout << L"Такой пользователь уже создан\n\n";
		Sleep(1500);
		return false;
	}

	int count = 0;
	for (size_t i = 0; i < login.size(); i++)
	{
		if (!loginSymblos.count(login[i]))
		{
			std::wcout << L"Некотректные символы в логине\n"
				<< L"Допустимые символы : A - Z, a - z, 0 - 9\n\n";
			Sleep(1400);
			return false;
		}
		if (!std::iswdigit(login[i]) && count < 5)
		{
			count++;
		}

	}
	if (count >= 4)
	{
		return true;
	}
	else
	{
		std::wcout << L"Слишком мало буквенных символов! Минимум 4 символа верхнего или нижнего регисота!";
			Sleep(1600);
		return false;
	}
}

bool CheckPass(const std::wstring& pass)
{
	if (pass.size() < minPass || pass.size() > maxPass)
	{
		std::wcout << L"Ошибка длины пароля! Допустимо от " << minPass << L" до " << maxPass << L"символов\n\n";
		Sleep(1500);
		return false;
	}


	int symbolCount = 0, letterCount = 0, letterCapCount = 0, numberCount = 0;
	for (size_t i = 0; i < pass.size(); i++)
	{
		if (!passSymblos.count(pass[i]))
		{
			std::wcout << L"Некотректные символы в логине\n"
				<< L"Допустимые символы : A - Z, a - z, 0 - 9\n\n";
			Sleep(1400);
			return false;
		}
		if (std::iswdigit(pass[i]) && numberCount < 2)
		{
			numberCount++;
		}
		else if (pass[i] >= L'A' && pass[i] <= L'Z' && letterCapCount < 1)
		{
			letterCapCount++;
		}
		else
		{
			symbolCount++;
		}

	}
	if (symbolCount > 0 && letterCount > 3 && letterCapCount > 0 && numberCount > 1)
	{
		return true;
	}
	else
	{
		std::wcout << L"Некоректный пароль! Минимальные требования:\n";
		std::wcout << L"Цифры - 2 и более\n";
		std::wcout << L"Нижний регистр букв - 4 и более\n";
		std::wcout << L"Верхний регистр букв - 1 и более\n";
		std::wcout << L"Специальные символы - 1 и более\n\n";
		Sleep(1600);
		return false;
	}
}

void CreateSet()
{
	for (wchar_t i = L'0'; i <= L'9'; i++)
	{
		loginSymblos.insert(i);
	}
	for (wchar_t i = L'A'; i <= L'Z'; i++)
	{
		loginSymblos.insert(i);
	}
	for (wchar_t i = L'a'; i <= L'z'; i++)
	{
		loginSymblos.insert(i);
	}
	for (wchar_t i = L'!'; i <= L'~'; i++)
	{
		passSymblos.insert(i);
	}
	isSetCreated = true;
}
