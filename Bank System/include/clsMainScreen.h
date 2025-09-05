#pragma once
#include <iostream>
#include <iomanip>
#include "clsInputValidate.h"
#include "clsScreen.h"
#include "clsClientListScreen.h"
#include "clsAddNewClientScreen.h"
#include "clsDeleteClientScreen.h"
#include "clsUpdateClientScreen.h"
#include "clsFindClientScreen.h"
#include "clsTransactionsScreen.h"
#include "clsManageUsers.h"
#include "Global.h"
class clsMainScreen : protected clsScreen
{
private:
    enum enMainMenuOptions {
        eListClients = 1, eAddNewClient = 2, eDeleteClient = 3,
        eUpdateClient = 4, eFindClient = 5, eShowTransactionsMenu = 6,
        eManageUsers = 7, eExist = 8
    };

    static short readMainMenuOption() {
        cout << setw(37) << left << "" << "Choose what do you want to do? [1 to 8]?";
        short choice = clsInputValidate::ReadShortNumberBetween(1, 8, "Enter Number between 1 to 8? ");
        return choice;
    }
     
    static void goBackToMainMenu() {
        cout << setw(37) << left << "" << "\n\tPress any key to go back to Main Menue...\n";

        system("pause>0");
        showMainMenu();
    }
     
    static void showAllClientsScreen()
    {
       // cout << "\nClient List Screen Will be here...\n";
        clsClientListScreen::showClientsList();

    }

    static void showAddNewClientsScreen()
    {
       // cout << "\nAdd New Client Screen Will be here...\n";
        clsAddNewClientScreen::showAddNewClientScreen();
    }

    static void showDeleteClientScreen()
    {
        //cout << "\nDelete Client Screen Will be here...\n";
        clsDeleteClientScreen::showDeleteClientScreen();
    }

    static void showUpdateClientScreen()
    {
        //cout << "\nUpdate Client Screen Will be here...\n";
        clsUpdateClientScreen::showUpdateClientScreen();
    }

    static void showFindClientScreen()
    {
        //cout << "\nFind Client Screen Will be here...\n";
        clsFindClientScreen::showFindClientScreen();
    }

    static void showTransactionsMenu()
    {
        //cout << "\nTransactions Menue Will be here...\n";
        clsTransactionsScreen::ShowTransactionsMenu();
    }

    static void showManageUsersMenu()
    {
       // cout << "\nUsers Menue Will be here...\n";
        clsManageUsersScreen::showManageUsersMenu();
    }

    /*static void showEndScreen()
    {
        cout << "\nEnd Screen Will be here...\n";

    }*/
    
    static void logout()
    {

        currentUser = clsUser::find("", ""); 
        //clsLoginScreen::showLoginScreen();
        //then it will go back to main function.
    }


    static void performMainMenuOption(enMainMenuOptions mainMenuOption) {
        switch (mainMenuOption) {
        case enMainMenuOptions::eListClients:
            system("cls");
            showAllClientsScreen();
            goBackToMainMenu();
            break;

        case enMainMenuOptions::eAddNewClient:
            system("cls");
            showAddNewClientsScreen();
            goBackToMainMenu();
            break;

        case enMainMenuOptions::eDeleteClient:
            system("cls");
            showDeleteClientScreen();
            goBackToMainMenu();
            break;

        case enMainMenuOptions::eUpdateClient:
            system("cls");
            showUpdateClientScreen();
            goBackToMainMenu();
            break;

        case enMainMenuOptions::eFindClient:
            system("cls");
            showFindClientScreen();
            goBackToMainMenu();
            break;
        
        case enMainMenuOptions::eShowTransactionsMenu:
            system("cls");
            showTransactionsMenu();
            goBackToMainMenu();
            break;

        case enMainMenuOptions::eManageUsers:
            system("cls");
            showManageUsersMenu();
            goBackToMainMenu();
            break;

        case enMainMenuOptions::eExist:
            system("cls");
           logout();
            break;
    }
    }  

public:
	static void showMainMenu() {
        system("cls");
        drawScreenHeader("\t\tMain Screen");

        cout << setw(37) << left << "" << "===========================================\n";
        cout << setw(37) << left << "" << "\t\t\tMain Menue\n";
        cout << setw(37) << left << "" << "===========================================\n";
        cout << setw(37) << left << "" << "\t[1] Show Client List.\n";
        cout << setw(37) << left << "" << "\t[2] Add New Client.\n";
        cout << setw(37) << left << "" << "\t[3] Delete Client.\n";
        cout << setw(37) << left << "" << "\t[4] Update Client Info.\n";
        cout << setw(37) << left << "" << "\t[5] Find Client.\n";
        cout << setw(37) << left << "" << "\t[6] Transactions.\n";
        cout << setw(37) << left << "" << "\t[7] Manage Users.\n";
        cout << setw(37) << left << "" << "\t[8] Logout.\n";
        cout << setw(37) << left << "" << "===========================================\n";

        performMainMenuOption((enMainMenuOptions)readMainMenuOption());

	}
};

