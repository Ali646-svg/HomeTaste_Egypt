/*
 * HomeTaste Egypt - Homemade Food Delivery System (CS211 / SCS213, Version 4)
 * Team members:
 *   Name: Ali Hamza   ID: 20256012
 *   Name: Mohamed Hossam   ID: 20255010
 *   Name: Osama Mohamed   ID: 20255006
 *   Name: Mostafa Mohamed   ID: 20255049
 *   Name: Mohamed Hazem   ID: 20255053
 */

#pragma once
#include <iostream>
#include <string>

using namespace std;

// User: abstract base class. Holds id, name and area; counts live users with a static counter.
class User{
protected:
	int userId = 0;
	string name = "Anonymouse";
	string area = "Unknown";
private:
	static int totalUsers;
public:
	User();
	User(int newUserId, string newName, string newArea);
	User(const User& other);
	virtual ~User();

	virtual void displayInfo() const = 0;
	virtual string getRole() const = 0;

	string getArea() const;
	string getName() const;
	int getUserId() const;
 	static int getTotalUsers();
};

