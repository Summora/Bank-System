#pragma once
#include <iostream>
#include <string>
#include "clsPerson.h"
#include "clsString.h"
#include <vector>
#include <fstream>

using namespace std;
class clsUser : public clsPerson
{
private:

    enum enMode { EmptyMode = 0, UpdateMode = 1, AddNewMode = 2 };
    enMode mode;
    string userName;
    string password;
    int permissions;

    bool markedForDelete = false;

    static clsUser convertLinetoUserObject(string line, string seperator = "#//#")
    {
        vector<string> vUserData;
        vUserData = clsString::Split(line, seperator);

        return clsUser(enMode::UpdateMode, vUserData[0], vUserData[1], vUserData[2],
            vUserData[3], vUserData[4], vUserData[5], stoi(vUserData[6]));

    }

    static string converUserObjectToLine(clsUser User, string Seperator = "#//#")
    {

        string UserRecord = "";
        UserRecord += User.getFirstName() + Seperator;
        UserRecord += User.getLastName() + Seperator;
        UserRecord += User.getEmail() + Seperator;
        UserRecord += User.getPhone() + Seperator;
        UserRecord += User.getUserName() + Seperator;
        UserRecord += User.getPassword() + Seperator;
        UserRecord += to_string(User.permissions);

        return UserRecord;

    }

    static  vector <clsUser> loadUsersDataFromFile()
    {

        vector <clsUser> vUsers;

        fstream myFile;
        myFile.open("Users.txt", ios::in);//read Mode

        if (myFile.is_open())
        {

            string Line;


            while (getline(myFile, Line))
            {

                clsUser User = convertLinetoUserObject(Line);

                vUsers.push_back(User);
            }

            myFile.close();

        }

        return vUsers;

    }

    static void saveUsersDataToFile(vector <clsUser> vUsers)
    {

        fstream myFile;
        myFile.open("Users.txt", ios::out);//overwrite

        string dataLine;

        if (myFile.is_open())
        {

            for (clsUser U : vUsers)
            {
                if (U.markedForDeleted() == false)
                {
                    //we only write records that are not marked for delete.  
                    dataLine = converUserObjectToLine(U);
                    myFile << dataLine << endl;

                }

            }

            myFile.close();

        }

    }

    void update()
    {
        vector <clsUser> vUsers;
        vUsers = loadUsersDataFromFile();

        for (clsUser& u : vUsers)
        {
            if (u.userName == userName)
            {
                u = *this;
                break;
            }

        }

        saveUsersDataToFile(vUsers);

    }

    void addNew()
    {

        addDataLineToFile(converUserObjectToLine(*this));
    }

    void addDataLineToFile(string  stDataLine)
    {
        fstream myFile;
        myFile.open("Users.txt", ios::out | ios::app);

        if (myFile.is_open())
        {

            myFile << stDataLine << endl;

            myFile.close();
        }

    }

    static clsUser getEmptyUserObject()
    {
        return clsUser(enMode::EmptyMode, "", "", "", "", "", "", 0);
    }

public:

    clsUser(enMode Mode, string FirstName, string LastName,
        string Email, string Phone, string UserName, string Password,
        int Permissions) :
        clsPerson(FirstName, LastName, Email, Phone)

    {
        mode = Mode;
        userName = UserName;
        password = Password;
        permissions = Permissions;
    }

    enum enPermissions {
        eAll = -1, pListClients = 1, pAddNewClient = 2, pDeleteClient = 4,
        pUpdateClients = 8, pFindClient = 16, pTranactions = 32, pManageUsers = 64
    };



    bool isEmpty()
    {
        return (mode == enMode::EmptyMode);
    }

    bool markedForDeleted()
    {
        return markedForDelete;
    }

    string getUserName()
    {
        return userName;
    }

    void setUserName(string UserName)
    {
        userName = UserName;
    }


    void setPassword(string Password)
    {
        password = Password;
    }

    string getPassword()
    {
        return password;
    }

    void setPermissions(int Permissions)
    {
        permissions = Permissions;
    }

    int getPermissions()
    {
        return permissions;
    }

    static clsUser find(string UserName)
    {
        fstream myFile;
        myFile.open("Users.txt", ios::in);//read Mode

        if (myFile.is_open())
        {
            string Line;
            while (getline(myFile, Line))
            {
                clsUser user = convertLinetoUserObject(Line);
                if (user.userName == UserName)
                {
                    myFile.close();
                    return user;
                }
            }

            myFile.close();

        }

        return getEmptyUserObject();
    }

    static clsUser find(string userName, string password)
    {

        fstream myFile;
        myFile.open("Users.txt", ios::in);//read Mode

        if (myFile.is_open())
        {
            string line;
            while (getline(myFile, line))
            {
                clsUser User = convertLinetoUserObject(line);
                if (User.getUserName() == userName && User.getPassword() == password)
                {
                    myFile.close();
                    return User;
                }

            }

            myFile.close();

        }
        return getEmptyUserObject();
    }

    enum enSaveResults { svFaildEmptyObject = 0, svSucceeded = 1, svFaildUserExists = 2 };

    enSaveResults Save()
    {

        switch (mode)
        {
        case enMode::EmptyMode:
        {
            if (isEmpty())
            {
                return enSaveResults::svFaildEmptyObject;
            }
        }

        case enMode::UpdateMode:
        {
            update();
            return enSaveResults::svSucceeded;

            break;
        }

        case enMode::AddNewMode:
        {
            //This will add new record to file or database
            if (clsUser::IsUserExist(userName))
            {
                return enSaveResults::svFaildUserExists;
            }
            else
            {
                addNew();
                //We need to set the mode to update after add new
                mode = enMode::UpdateMode;
                return enSaveResults::svSucceeded;
            }

            break;
        }
        }

    }

    static bool IsUserExist(string UserName)
    {

        clsUser User = clsUser::find(UserName);
        return (!User.isEmpty());
    }

    bool Delete()
    {
        vector <clsUser> _vUsers;
        _vUsers = loadUsersDataFromFile();

        for (clsUser& U : _vUsers)
        {
            if (U.userName == userName)
            {
                U.markedForDelete = true;
                break;
            }

        }

        saveUsersDataToFile(_vUsers);

        *this = getEmptyUserObject();

        return true;

    }

    static clsUser GetAddNewUserObject(string UserName)
    {
        return clsUser(enMode::AddNewMode, "", "", "", "", UserName, "", 0);
    }

    static vector <clsUser> GetUsersList()
    {
        return loadUsersDataFromFile();
    }

    bool CheckAccessPermission(enPermissions Permission)
    {
        if (this->permissions == enPermissions::eAll)
            return true;

        if ((Permission & this->permissions) == Permission)
            return true;
        else
            return false;

    }

};

