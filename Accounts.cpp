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

		std::wcout << L"ID\t" << std::left << std::setw(maxLogin) << L"Логин\t" << std::setw(maxPass) << L"  Пароль\t\t" << std::setw(statusArr[0].size() + 2) << L"  Роль\t\t" << L"    Продажи\t\t" << L"  Штрафы\n\n";
		
		for (size_t i = 0; i < userSize; i++)
		{
			std::wcout << userId[i] << L"\t" << std::left << std::setw(maxLogin) << loginArr[i] << L"\t" << std::setw(maxPass) << passArr[i] << L"\t" << std::setw(statusArr[0].size() + 2) << statusArr[i] << L"\t\t" << std::fixed << std::setprecision(2) << salesArr[i] << L"\t\t  " << fineArr[i] << L"\n";
		}

		std::wcout << L"\n\n";
		
	}
	if (mode == 1)
	{
		system("cls");

		std::wcout << L"ID\t" << std::left << std::setw(maxLogin) << L"Логин\t" << std::setw(maxPass) << L"  Пароль\t\t" << std::setw(statusArr[0].size() + 2) << L"  Роль\t\t" << L"    Продажи\t\t" << L"  Штрафы\n\n";

		for (size_t i = 1; i < userSize; i++)
		{
			std::wcout << userId[i] << L"\t" << std::left << std::setw(maxLogin) << loginArr[i] << L"\t" << std::setw(maxPass) << passArr[i] << L"\t" << std::setw(statusArr[0].size() + 2) << statusArr[i] << L"\t\t" << std::fixed << std::setprecision(2) << salesArr[i] << L"\t\t  " << fineArr[i] << L"\n";
		}

		std::wcout << L"\n\n";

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
			//to do
		}
		else if (choose == L"6")
		{
			DeleteAccount();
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
			std::wcout << L"Введите роль для нового пользователя или \"exit\" для выхода: \n";
			std::wcout << L"1 - Сотрудник\n";
			std::wcout << L"2 - Администратор\n\n";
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

				std::wcout << L"\n\nУчетная запись создана\n\n";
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
		std::wcout << L"Ошибка длины пароля! Допустимо от " << minPass << L" до " << maxPass << L" символов\n\n";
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
		else if (pass[i] >= L'a' && pass[i] <= L'z' && letterCount < 4)
		{
			letterCount++;
		}
		else
		{
			symbolCount++;
		}

	}
	if (symbolCount >= 1 && letterCount >= 4 && letterCapCount >= 1 && numberCount >= 2)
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

void ChangePass()
{
	std::wstring chooseId, choose, currentPass, newPass, verifyPass;
	int id = 0;
	while (true)
	{
		if (currentStatus == L"SuperAdmin")
		{
			ShowUsers();
		}
		else if (currentStatus == L"Admin")
		{
			ShowUsers(1);
		}
		else
		{
			std::wcerr << L"\n\n_CHANGE_PASS_ACCESS_ERROR_\n\n";
		}

		std::wcout << L"Введите ID пользователя или \"exit\" для выхода: ";
		Getline(chooseId);
		if (chooseId == L"exit" || chooseId == L"Exit")
		{
			std::wcout << L"Отмена смены пароля\n\n";
			Sleep(1500);
			return;
		}

		if (currentStatus == L"SuperAdmin" && IsNumber(chooseId))
		{
			id = std::stoi(chooseId);
			if (id < 0 || id > userSize - 1)
			{
				Err();
				continue;
			}
		}
		else if (currentStatus == L"Admin" && IsNumber(chooseId))
		{
			id = std::stoi(chooseId);
			if (id < 0 || id > userSize - 1)
			{
				Err();
				continue;
			}
		}
		else
		{
			continue;
		}

		system("cls");
		std::wcout << L"Введите старый пароль: ";
		Getline(currentPass);
		std::wcout << L"Введите новый пароль: ";
		Getline(newPass);
		std::wcout << L"Потвердите новый пароль: ";
		Getline(verifyPass);

		if (currentPass == passArr[id] && CheckPass(newPass) && newPass == verifyPass)
		{
			while (true)
			{
				system("cls");
				std::wcout << passArr[id] << L"----->" << newPass << L"\n\n";
				std::wcout << L"Подтвердить?\n1 - Да\n2 - Нет\n\nВвод: ";
				Getline(choose);
				if (choose == L"1")
				{
					std::wcout << L"Успешное изменение пароля\n\n";
					passArr[id] = newPass;
					Sleep(1500);
					break;
				}
				else if (choose == L"2")
				{
					std::wcout << L"Отмена изменения пароля\n";
					Sleep(1500);
					break;
				}
				else
				{
					Err();
				}
			}
		}
		else
		{
			Err();
		}
	}
}

void ChangeStatus()
{
	std::wstring chooseId, choose, chooseStatus;
	int id = 0;
	while (true)
	{
		if (currentStatus != L"SuperAdmin")
		{
			std::wcout << L"У вас недостаточно полномочий\n\n";
			Sleep(1200);
			return;
		}

		ShowUsers(1);
		std::wcout << L"Введите ID пользователя или \"exit\" для выхода: ";
		Getline(chooseId);
		if (chooseId == L"exit" || chooseId == L"Exit")
		{
			std::wcout << L"Отмена изменения роли\n\n";
			Sleep(1500);
			return;
		}
		if (IsNumber(chooseId))
		{
			id = std::stoi(chooseId);
			if (id < 1 || id > userSize - 1)
			{
				Err();
			}
			else
			{
				while (true)
				{
					system("cls");
					std::wcout << L"Введите роль для пользователя или \"exit\" для выхода: \n";
					std::wcout << L"1 - Сотрудник\n";
					std::wcout << L"2 - Администратор\n\n";
					std::wcout << L"Ввод: ";
					Getline(choose);
					if (choose == L"exit" || choose == L"Exit")
					{
						std::wcout << L"Отмена изменения роли\n\n";
						Sleep(1500);
						return;
					}
					if (choose == L"1")
					{
						chooseStatus = L"User";
						break;
					}
					else if (choose == L"2")
					{
						std::wcout << L"Для подтверждения введите пароль Супер Администратора: ";
						Getline(choose);
						if (choose == passArr[0])
						{
							chooseStatus = L"Admin";
							break;
						}
						else
						{
							Err();
						}
					}

					else
					{
						Err();
					}

				}

				while (true)
				{
					system("cls");
					std::wcout << statusArr[id] << L"----->" << chooseStatus << L"\n\n";
					std::wcout << L"Подтвердить?\n1 - Да\n2 - Нет\n\nВвод: ";
					Getline(choose);
					if (choose == L"1")
					{
						std::wcout << L"Успешное изменение роли\n\n";
						statusArr[id] = chooseStatus;
						Sleep(1500);
						break;
					}
					else if (choose == L"2")
					{
						std::wcout << L"Отмена изменения роли\n";
						Sleep(1500);
						break;
					}
					else
					{
						Err();
					}
				}
			}
		}
	}
}

void DeleteAccount()
{
	std::wstring chooseId, choose, pass, verifyPass;
	int id = 0;
	while (true)
	{
		ShowUsers(1);
		std::wcout << L"Введите ID пользователя или \"exit\" для выхода: ";
		Getline(chooseId);
		if (chooseId == L"exit" || chooseId == L"Exit")
		{
			std::wcout << L"Заверешние операции удаления ккаунта\n\n";
			Sleep(1500);
			return;
		}
		else if (IsNumber(chooseId))
		{
			id = std::stoi(chooseId);
			if (id < 1 || id > userSize - 1)
			{
				Err();
			}
			else if (currentStatus == L"Admin" && statusArr[id] == L"Admin")
			{
				std::wcout << L"Вы не можете удалить другого администратора\n\n";
				Sleep(1500);
			}
			else
			{
				while (true)
				{
					system("cls");
					std::wcout << L"Удалить пользователя " << loginArr[id];
					std::wcout << L"?\nВведите свой пароль или \"exit\" для выхода: ";
					Getline(pass);
					if (pass == L"exit" || pass == L"Exit")
					{
						std::wcout << L"Отмена удаления пользователя\n\n";
						Sleep(1500);
						return;
					}
					std::wcout << L"Повторите ввод пароля: ";
					Getline(verifyPass);

					if (pass == passArr[currentId] && pass == verifyPass)
					{
						std::wcout << L"Удаление пользователя";
						for (size_t i = 0; i < 3; i++)
						{
							Sleep(650);
							std::wcout << L" .";
						}
						Sleep(650);


						ArrDeleteByIndex(userId, userSize, id);
						ArrDeleteByIndex(loginArr, userSize, id);
						ArrDeleteByIndex(passArr, userSize, id);
						ArrDeleteByIndex(statusArr, userSize, id);
						ArrDeleteByIndex(fineArr, userSize, id);
						ArrDeleteByIndex(salesArr, userSize, id);
						userSize--;

						for (size_t i = id; i < userSize; i++)
						{
							userId[i] = i;
						}
						if (id < currentId)
						{
							currentId--;
						}


						std::wcout << L"\n\nПользователь успено удален\n\n";
						Sleep(1500);
						break;
					}
					else
					{
						Err();
					}
				}
			}
		}
	}
}


