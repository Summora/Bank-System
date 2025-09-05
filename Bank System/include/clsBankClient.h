#pragma once
#include<iostream>
#include<string>
#include <vector>
#include <fstream>
#include "clsPerson.h"
#include "clsString.h"
class clsBankClient : public clsPerson 
{
private:
	enum enMode { EmptyMode = 0, UpdateMode = 1,AddNewMode=2  };
	enMode mode;
	
	string accountNumber, pinCode;
	float accountBalance; 
	bool markedForDelete = false;

	static clsBankClient convertLineToClientObject(string line, string seprator = "#//#") {
		vector <string> vClientData;
		vClientData = clsString::Split(line, seprator);

		return clsBankClient(enMode::UpdateMode, vClientData[0],vClientData[1],
			vClientData[2], vClientData[3], vClientData[4], vClientData[5], stod(vClientData[6]));
	}

	static string convertClientObjectToLine(clsBankClient client, string seperator = "#//#") {
		string stClientRecord = "";
		stClientRecord += client.getFirstName() + seperator;
		stClientRecord += client.getLastName() + seperator;
		stClientRecord += client.getEmail() + seperator;
		stClientRecord += client.getPhone() + seperator;
		stClientRecord += client.getAccountNumber() + seperator;
		stClientRecord += client.getPinCode() + seperator;
		stClientRecord += to_string(client.accountBalance);
		
		return stClientRecord;
	}

	static vector <clsBankClient> loadClientsDataFromFile() {
		vector <clsBankClient> vClients;
		fstream myFile;
		myFile.open("clients.txt", ios::in);
		if (myFile.is_open()) {
			string line;
			while (getline(myFile, line)) {
				clsBankClient client = convertLineToClientObject(line);
				vClients.push_back(client);
			}
			myFile.close();
		}
		return vClients;
	}

	static void saveClientDataToFile(vector<clsBankClient> vClients) {
		fstream myFile;
		myFile.open("Clients.txt", ios::out);
		string dataLine;
		if (myFile.is_open()) {
			for (clsBankClient c : vClients) {
				dataLine = convertClientObjectToLine(c);
				myFile << dataLine << endl;
			}
			myFile.close();
		}
	}

	void update() {
		vector <clsBankClient> vClients;
		vClients = loadClientsDataFromFile();

		for (clsBankClient& c : vClients) {
			if (c.getAccountNumber() == getAccountNumber()) {
				c = *this;
				break;
			}
		}
		saveClientDataToFile(vClients);
	}

	void addDataLineToFile(string stDataLine) {
		fstream myFile;
		myFile.open("clients.txt", ios::out | ios::app);

		if (myFile.is_open()) {
			myFile << stDataLine << endl;
			myFile.close();
		}
	}

	static clsBankClient getEmptyClientObject() {
		return clsBankClient(enMode::EmptyMode, "", "", "", "", "", "", 0);
	}

	void addNew() {
		addDataLineToFile(convertClientObjectToLine(*this));  
	}

	public:
		clsBankClient(enMode mode, string firstName, string lastName,
			string email, string phone, string accountNumber, string pinCode,
			float accountBalance) :
			clsPerson(firstName, lastName, email, phone) {
			this->mode = mode;
			this->accountNumber = accountNumber;
			this->pinCode = pinCode;
			this->accountBalance = accountBalance;
		}

		bool isEmpty() {
			return (mode == enMode::EmptyMode);
		}

		string getAccountNumber() {
			return accountNumber;
		}

		void setPinCode(string pinCode) {
			this->pinCode = pinCode;
		}

		string getPinCode() {
			return pinCode;
		}

		void setAccountBalance(float accountBalance) {
			this->accountBalance = accountBalance;
		}

		float getAccountBalance() {
			return accountBalance;
		}

		/*void print() {
			cout << "\nClient Card:";
			cout << "\n-------------------";
			cout << "\nFirst Name:    " << getFirstName();
			cout << "\nLast Name:     " << getLastName();
			cout << "\nFull Name:     " << fullName();
			cout << "\nEmail:         " << getEmail();
			cout << "\nPhone:         " << getPhone();
			cout << "\nAccountNumber: " << getAccountNumber();
			cout << "\nPin Code:      " << getPinCode();
			cout << "\nBalance:       " << getAccountBalance();
			cout << "\n---  ----------------\n";
		}*/

		static clsBankClient find(string accountNumber) {
			fstream myFile;
			myFile.open("clients.txt", ios::in);
			if (myFile.is_open()) {
				string line;
				while (getline(myFile, line)) {
					clsBankClient client = convertLineToClientObject(line);
					if (client.getAccountNumber() == accountNumber) {
						myFile.close();
						return client;
					}
				}
				myFile.close();
			}
			return getEmptyClientObject();
		}

		static clsBankClient find(string accountNumber, string PinCode) {
			fstream myFile;
			myFile.open("clients.txt", ios::in);

			if (myFile.is_open()) {
				string line;
				while (getline(myFile, line)) {
					clsBankClient client = convertLineToClientObject(line);
					if (client.getAccountNumber() == accountNumber && client.pinCode == PinCode) {
						myFile.close();
						return client;
					}
				}
				myFile.close();
			}
			return getEmptyClientObject();
		}

		enum enSaveResults{svFailedEmptyObject = 0, svSucceeded=1, svFailedAccountNumberExists = 2
		};

		enSaveResults save() {
			switch (mode) {
			case enMode::EmptyMode:
				return enSaveResults::svFailedEmptyObject;
				break;
			case enMode::UpdateMode:
				update();
				return enSaveResults::svSucceeded;
				break;
			case enMode::AddNewMode:
				if (clsBankClient::isClientExist(accountNumber))
					return enSaveResults::svFailedAccountNumberExists;
				else {
					addNew();
					mode = enMode::UpdateMode;
					return enSaveResults::svSucceeded;

				}
			}
		}

		static bool isClientExist(string accountNumber) {
			clsBankClient client = clsBankClient::find(accountNumber);
				return (!client.isEmpty());
		}

		static clsBankClient getAddNewClientObject(string accountNumber) {
			return clsBankClient(enMode::AddNewMode, "", "", "", "", accountNumber, "",0);
		}

		bool Delete()  {
			vector <clsBankClient> vClients;
			vClients = loadClientsDataFromFile();

			for (clsBankClient& c : vClients) {
				if (c.getAccountNumber() == accountNumber) {
					c.markedForDelete = true;
					break;
				}
			}

			saveClientDataToFile(vClients);

			*this = getEmptyClientObject();

			return true;
		}

		static vector <clsBankClient> getClientsList() {
			return loadClientsDataFromFile();
		}

		static double getTotalBalances() {
			vector <clsBankClient> vClients = clsBankClient::getClientsList();
			double totalBalances = 0;

			for (clsBankClient client : vClients) {
				totalBalances += client.accountBalance;
			}
			return totalBalances;
		}

		void deposit(double amount) {
			accountBalance += amount;
			save(); 
		}

		bool withdraw(double amount) {
			if (amount > accountBalance) return false;

			else {
				accountBalance -= amount;
				save();
			}
		}

		bool markedForDeleted()
		{
			return markedForDelete;
		}
};  

