#pragma once

#include <iostream>
#include "clsScreen.h"
#include "clsBankClient.h"
#include "clsInputValidate.h"

class clsWithdrawScreen : protected clsScreen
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

    static string readAccountNumber()
    {
        string accountNumber = "";
        cout << "\nPlease enter AccountNumber? ";
        cin >> accountNumber;
        return accountNumber;
    }

public:

    static void showWithdrawScreen()
    {
        drawScreenHeader("\t   Withdraw Screen");

        string accountNumber = readAccountNumber();


        while (!clsBankClient::isClientExist(accountNumber))
        {
            cout << "\nClient with [" << accountNumber << "] does not exist.\n";
            accountNumber = readAccountNumber();
        }

        clsBankClient client = clsBankClient::find(accountNumber);
        printClient(client);


        double amount = 0;
        cout << "\nPlease enter Withdraw amount? ";
        amount = clsInputValidate::ReadDblNumber();

        cout << "\nAre you sure you want to perform this transaction? ";
        char answer = 'n';
        cin >> answer;

        if (answer == 'Y' || answer == 'y')
        {
            if (client.withdraw(amount))
            {
                cout << "\nAmount Withdrew Successfully.\n";
                cout << "\nNew Balance Is: " << client.getAccountBalance();
            }
            else
            {
                cout << "\nCannot withdraw, Insuffecient Balance!\n";
                cout << "\nAmout to withdraw is: " << amount;
                cout << "\nYour Balance is: " << client.getAccountBalance();

            }
        }
        else
        {
            cout << "\nOperation was cancelled.\n";
        }

    }

};

