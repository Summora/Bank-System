#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include <iomanip>
#include "clsDepositScreen.h"
#include "clsWithdrawScreen.h"
#include "clsTotalBalancesScreen.h"
using namespace std;

class clsTransactionsScreen :protected clsScreen
{


private:
    enum enTransactionsMenuOptions {
        eDeposit = 1, eWithdraw = 2,
        eShowTotalBalance = 3, eShowMainMenue = 4
    };

    static short readTransactionsMenueOption()
    {
        cout << setw(37) << left << "" << "Choose what do you want to do? [1 to 4]? ";
        short choice = clsInputValidate::ReadShortNumberBetween(1, 4, "Enter Number between 1 to 4? ");
        return choice;
    }


    static void showDepositScreen()
    {
        //cout << "\n Deposit Screen will be here.\n";
        clsDepositScreen::showDepositScreen();
    }

    static void showWithdrawScreen()
    {
        //cout << "\n Withdraw Screen will be here.\n";
        clsWithdrawScreen::showWithdrawScreen();
    }

    static void showTotalBalancesScreen()
    {
       // cout << "\n Balances Screen will be here.\n";
        clsTotalBalancesScreen::showTotalBalances();
    }

    static void goBackToTransactionsMenue()
    {
        cout << "\n\nPress any key to go back to Transactions Menue...";
        system("pause>0");
        ShowTransactionsMenu();

    }

    static void performTransactionsMenueOption(enTransactionsMenuOptions TransactionsMenueOption)
    {
        switch (TransactionsMenueOption)
        {
        case enTransactionsMenuOptions::eDeposit:
        {
            system("cls");
            showDepositScreen();
            goBackToTransactionsMenue();
            break;
        }

        case enTransactionsMenuOptions::eWithdraw:
        {
            system("cls");
            showWithdrawScreen();
            goBackToTransactionsMenue();
            break;
        }

        case enTransactionsMenuOptions::eShowTotalBalance:
        {
            system("cls");
            showTotalBalancesScreen();
            goBackToTransactionsMenue();
            break;
        }


        case enTransactionsMenuOptions::eShowMainMenue:
        {
            //do nothing here the main screen will handle it :-) ;
        }
        }


    }



public:


    static void ShowTransactionsMenu()
    {


        system("cls");
        drawScreenHeader("\t  Transactions Screen");

        cout << setw(37) << left << "" << "===========================================\n";
        cout << setw(37) << left << "" << "\t\t  Transactions Menue\n";
        cout << setw(37) << left << "" << "===========================================\n";
        cout << setw(37) << left << "" << "\t[1] Deposit.\n";
        cout << setw(37) << left << "" << "\t[2] Withdraw.\n";
        cout << setw(37) << left << "" << "\t[3] Total Balances.\n";
        cout << setw(37) << left << "" << "\t[4] Main Menue.\n";
        cout << setw(37) << left << "" << "===========================================\n";

        performTransactionsMenueOption((enTransactionsMenuOptions)readTransactionsMenueOption());
    }

};

