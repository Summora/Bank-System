#pragma once

#include <iostream>
#include "clsScreen.h"
#include "clsUser.h"
#include <iomanip>
#include "clsMainScreen.h"
#include "Global.h"

class clsLoginScreen :protected clsScreen
{

private:

    static  void login()
    {
        bool loginFailed = false;

        string username, password;
        do
        {

            if (loginFailed)
            {
                cout << "\nInvlaid Username/Password!\n\n";
            }

            cout << "Enter Username? ";
            cin >> username;

            cout << "Enter Password? ";
            cin >> password;

            currentUser = clsUser::find(username, password);

            loginFailed = currentUser.isEmpty();

        } while (loginFailed);

        clsMainScreen::showMainMenu();

    }

public:


    static void showLoginScreen()
    {
        system("cls");
        drawScreenHeader("\t  Login Screen");
        login();

    }

};

