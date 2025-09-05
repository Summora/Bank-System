#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsPerson.h"
#include "clsBankClient.h"
#include "clsInputValidate.h"

class clsUpdateClientScreen :protected clsScreen

{
private:

    static void printClient(clsBankClient client)
    {
        cout << "\nClient Card:";
        cout << "\n___________________";
        cout << "\nFirstName   : " << client.getFirstName();
        cout << "\nLastName    : " << client.getLastName();
        cout << "\nFull Name   : " << client.fullName();
        cout << "\nEmail       : " << client.getEmail();
        cout << "\nPhone       : " << client.getPhone();
        cout << "\nAcc. Number : " << client.getAccountNumber();
        cout << "\nPassword    : " << client.getPinCode();
        cout << "\nBalance     : " << client.getAccountBalance();
        cout << "\n___________________\n";

    }

    static void readClientInfo(clsBankClient& client)
    {
        cout << "\nEnter FirstName: ";
        client.setFirstName(clsInputValidate::ReadString());

        cout << "\nEnter LastName: ";
        client.setLastName(clsInputValidate::ReadString());

        cout << "\nEnter Email: ";
        client.setEmail(clsInputValidate::ReadString());

        cout << "\nEnter Phone: ";
        client.setPhone(clsInputValidate::ReadString());

        cout << "\nEnter PinCode: ";
        client.setPinCode(clsInputValidate::ReadString());

        cout << "\nEnter Account Balance: ";
        client.setAccountBalance(clsInputValidate::ReadFloatNumber());
    }

public:

    static void showUpdateClientScreen()
    {

        drawScreenHeader("\tUpdate Client Screen");

        string accountNumber = "";

        cout << "\nPlease Enter client Account Number: ";
        accountNumber = clsInputValidate::ReadString();

        while (!clsBankClient::isClientExist(accountNumber))
        {
            cout << "\nAccount number is not found, choose another one: ";
            accountNumber = clsInputValidate::ReadString();
        }
         
        clsBankClient client = clsBankClient::find(accountNumber);

        printClient(client);

        cout << "\nAre you sure you want to update this client y/n? ";

        char answer = 'n';
        cin >> answer;

        if (answer == 'y' || answer == 'Y')
        {

            cout << "\n\nUpdate Client Info:";
            cout << "\n____________________\n";


            readClientInfo(client);

            clsBankClient::enSaveResults saveResult;

            saveResult = client.save();

            switch (saveResult)
            {
            case  clsBankClient::enSaveResults::svSucceeded:
            {
                cout << "\nAccount Updated Successfully :-)\n";

                printClient(client);
                break;
            }
            case clsBankClient::enSaveResults::svFailedEmptyObject:
            {
                cout << "\nError account was not saved because it's Empty";
                break;

            }

            }

        }

    }
};

