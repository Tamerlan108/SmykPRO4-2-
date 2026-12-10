#include "Authorization.hpp"

void Start()
{

	while (true)
	{
		if (Login())
		{
			if (currentStatus == L"SuperAdmin")
			{
				std::wstring choose = L"0";
				std::wcout << L"\nВыберите - основной склад = 1 или создать склад = 2\n";
				Getline(choose);
				if(choose == L"1")
				{
				CreateStorage();
				}
				else if (choose == L"2")
				{
					CreateNewStorage();
				}
				SuperAdminMenu();
			}
			else if (currentStatus == L"Admin")
			{
				//TO_DO
				std::wcout << L"Admin menu не сделано\n";
			}
			else if (currentStatus == L"User")
			{
				//TO_DO
				std::wcout << L"User menu не сделано\n";
			}
			else
			{
				std::wcerr << L"\n\n_CURRENT_STATUS_LOGIN_ERROR_\n\n";
			}
		}
		else
		{
			system("cls");
			std::wcout << L"\n\n\n\t\t\tВсего доброго\n\n\n";
			Sleep(1500);
			break;
		}
	}
}

bool Login()
{
	std::wstring login, pass;

	while (true)
	{
		system("cls");
		std::wcout << L"\n\n\n\t\t\tДобро пожаловать!\n\n\t\t\tПодтерись у Тимура\n\n\n";
		std::wcout << L"Введите логин или \"exit\" для выхода: ";
		Getline(login);
		if (login == L"exit" || login == L"Exit")
		{
			return false;
		}
		else
		{
			std::wcout << L"Введите пароль: ";
			Getline(pass);
			for (size_t i = 0; i < userSize; i++)
			{
				if (login == loginArr[i] && pass == passArr[i])
				{
					std::wcout << L"Добро пожаловать " << loginArr[i] << L"\n";
					std::wcout << L"Ваш уровень доступа: " << statusArr[i] << L"\n";
					currentId = userId[i];
					currentStatus = statusArr[i];
					Sleep(1600);
					return true;
				}
			}
			std::wcout << L"Неверный логин или пароль. Повторите попытку\n\n";
			Sleep(1500);
		}
	}
}

void SuperAdminMenu()
{
	std::wstring choose;
	while (true)
	{
		system("cls");

		std::wcout << L"1 - Начать продажу\n";
		std::wcout << L"2 - Показать склад\n";
		std::wcout << L"3 - Пополнить товары\n";
		std::wcout << L"4 - Списать товары\n";
		std::wcout << L"5 - Изменить цены\n";
		std::wcout << L"6 - Редактировать склад\n";
		std::wcout << L"7 - Редактировать сотрудников\n";
		std::wcout << L"8 - Отчёт о прибыли\n";
		std::wcout << L"0 - Выход\n";
		Getline(choose);

		if (choose ==L"1")
		{
			Selling();
		}
		else if (choose ==L"2")
		{
			ShowStorage(); system("pause");
		}
		else if (choose == L"3")
		{
			AddProduct();
		}
		else if (choose == L"4")
		{
			RemoveProduct();
		}
		else if (choose == L"5")
		{
			ChangePrice();
		}
		else if (choose == L"6")
		{
			ChangeStorage();
		}
		else if (choose == L"7")
		{
			ChangeAccounts();
		}
		else if (choose == L"8")
		{

		}
		else if (choose == L"0")
		{

		}
		else
		{
			Err();
		}
	}
}
