#pragma once

#include <iostream>
#include "clsScreen.h"
#include "clsUser.h"
#include "clsInputValidate.h"
#include <iomanip>

class clsAddNewUserScreen : protected clsScreen
{
private:

    static void readUserInfo(clsUser& user)
    {
        cout << "\nEnter FirstName: ";
        user.setFirstName(clsInputValidate::ReadString());

        cout << "\nEnter LastName: ";
        user.setLastName(clsInputValidate::ReadString());

        cout << "\nEnter Email: ";
        user.setEmail(clsInputValidate::ReadString());

        cout << "\nEnter Phone: ";
        user.setPhone(clsInputValidate::ReadString());

        cout << "\nEnter Password: ";
        user.setPassword(clsInputValidate::ReadString());

        cout << "\nEnter Permission: ";
        user.setPermissions(readPermissionsToSet());
    }

    static void printUser(clsUser user)
    {
        cout << "\nUser Card:";
        cout << "\n___________________";
        cout << "\nFirstName   : " << user.getFirstName();
        cout << "\nLastName    : " << user.getLastName();
        cout << "\nFull Name   : " << user.fullName();
        cout << "\nEmail       : " << user.getEmail();
        cout << "\nPhone       : " << user.getPhone();
        cout << "\nUser Name   : " << user.getUserName();
        cout << "\nPassword    : " << user.getPassword();
        cout << "\nPermissions : " << user.getPermissions();
        cout << "\n___________________\n";

    }

    static int readPermissionsToSet()
    {

        int permissions = 0;
        char answer = 'n';


        cout << "\nDo you want to give full access? y/n? ";
        cin >> answer;
        if (answer == 'y' || answer == 'Y')
        {
            return -1;
        }

        cout << "\nDo you want to give access to : \n ";

        cout << "\nShow Client List? y/n? ";
        cin >> answer;
        if (answer == 'y' || answer == 'Y')
        {


            permissions += clsUser::enPermissions::pListClients;
        }

        cout << "\nAdd New Client? y/n? ";
        cin >> answer;
        if (answer == 'y' || answer == 'Y')
        {
            permissions += clsUser::enPermissions::pAddNewClient;
        }

        cout << "\nDelete Client? y/n? ";
        cin >> answer;
        if (answer == 'y' || answer == 'Y')
        {
          permissions += clsUser::enPermissions::pDeleteClient;
        }

        cout << "\nUpdate Client? y/n? ";
        cin >> answer;
        if (answer == 'y' || answer == 'Y')
        {
            permissions += clsUser::enPermissions::pUpdateClients;
        }

        cout << "\nFind Client? y/n? ";
        cin >> answer;
        if (answer == 'y' || answer == 'Y')
        {
            permissions += clsUser::enPermissions::pFindClient;
        }

        cout << "\nTransactions? y/n? ";
        cin >> answer;
        if (answer == 'y' || answer == 'Y')
        {
            permissions += clsUser::enPermissions::pTranactions;
        }

        cout << "\nManage Users? y/n? ";
        cin >> answer;
        if (answer == 'y' || answer == 'Y')
        {
            
                permissions += clsUser::enPermissions::pManageUsers;
        }

        return permissions;

    }

public:

    static void ShowAddNewUserScreen()
    {

        drawScreenHeader("\t  Add New User Screen");

        string userName = "";

        cout << "\nPlease Enter UserName: ";
        userName = clsInputValidate::ReadString();
        while (clsUser::IsUserExist(userName))
        {
            cout << "\nUserName Is Already Used, Choose another one: ";
            userName = clsInputValidate::ReadString();
        }

        clsUser newUser = clsUser::GetAddNewUserObject(userName);

        readUserInfo(newUser);

        clsUser::enSaveResults saveResult;

        saveResult = newUser.Save();

        switch (saveResult)
        {
        case  clsUser::enSaveResults::svSucceeded:
        {
            cout << "\nUser Addeded Successfully :-)\n";
            printUser(newUser);
            break;
        }
        case clsUser::enSaveResults::svFaildEmptyObject:
        {
            cout << "\nError User was not saved because it's Empty";
            break;

        }
        case clsUser::enSaveResults::svFaildUserExists:
        {
            cout << "\nError User was not saved because UserName is used!\n";
            break;

        }
        }
    }



};

