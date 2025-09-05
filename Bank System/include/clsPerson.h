#pragma once
#include <iostream>
using namespace std;
class clsPerson {
private:
	string firstName, lastName, email, phone;

public:

	clsPerson(string firstName, string lastName, string email, string phone) {
		this->firstName = firstName;
		this->lastName = lastName;
		this->email = email;
	}

	void setFirstName(string firstName) {
		this->firstName = firstName;
	}

	string getFirstName() {
		return firstName;
	}

	void setLastName(string lastName) {
		this->lastName = lastName;
	}

	string getLastName() {
		return lastName;
	}

	void setEmail(string email) {
		this->email = email;
	}

	string getEmail() {
		return email;
	}

	void setPhone(string phone) {
		this->phone = phone;
	}

	string getPhone() {
		return phone;
	}

	string fullName() {
		return firstName + lastName;
	}
};
