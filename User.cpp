/*
 * HomeTaste Egypt - Homemade Food Delivery System (CS211 / SCS213, Version 4)
 * Team members:
 *   Name: Ali Hamza   ID: 20256012
 *   Name: Mohamed Hossam   ID: 20255010
 *   Name: Osama Mohamed   ID: 20255006
 *   Name: Mostafa Mohamed   ID: 20255049
 *   Name: Mohamed Hazem   ID: 20255053
 */


#include "User.h"
#include <iostream>

using namespace std;

int User::totalUsers = 0;

User::User()
{
	totalUsers++;
}

User::User(int newUserId, string newName, string newArea)
	: userId(newUserId), name(newName), area(newArea)
{
	totalUsers++;
}

// Copy constructor: a copy is a new user, so the static counter must go up too.
User::User(const User& other)
	:userId(other.userId), name(other.name), area(other.area)
{
	totalUsers++;
}

// Every destroyed user decreases the static counter.
User::~User()
{
	totalUsers--;
}

string User::getArea() const
{
	return area;
}

string User::getName() const
{
	return name;
}

int User::getUserId() const
{
	return userId;
}

int User::getTotalUsers()
{
	return totalUsers;
}

