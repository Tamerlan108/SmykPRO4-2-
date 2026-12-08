#include "Sellings.hpp"

size_t checkSize = 0;
size_t* idArrCheck = nullptr;
std::wstring* nameArrCheck = nullptr;
size_t* countArrCheck = nullptr;
double* priceArrCheck = nullptr;
double* totalPriceArrCheck = nullptr;

double cashIncome = 0.0;
double nonCashIncome = 0.0;
double cashBox = rand() % 15000 + 50000;


void Selling()
{
	
	std::wstring chooseId;
	bool isSellingBegin = false;
	int id = 0;

	while (true)
	{
		ShowStorage();
		std::wcout << L"Введите ID товара для покупки или \"exit\"для завершение покупок: ";
		Getline(chooseId);

			if (chooseId == L"exit" || chooseId == L"Exit" && !isSellingBegin)
			{
				std::wcout << L"Выход без покупок\n\n";
				Sleep(1500);
				return;
			}
			else if (chooseId == L"exit" || chooseId == L"Exit")
			{

			}
			else if (IsNumber(chooseId))
			{
				id = std::stoi(chooseId) - 1;
				if (id < 0 || id > sizeSt - 1)
				{
					Err();
				}
			}
			else
			{
				// continue;
			}


	}
}
