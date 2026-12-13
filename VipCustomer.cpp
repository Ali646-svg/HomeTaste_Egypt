/*
 * HomeTaste Egypt - Homemade Food Delivery System (CS211 / SCS213, Version 4)
 * Team members:
 *   Name: Ali Hamza   ID: 20256012
 *   Name: Mohamed Hossam   ID: 20255010
 *   Name: Osama Mohamed   ID: 20255006
 *   Name: Mostafa Mohamed   ID: 20255049
 *   Name: Mohamed Hazem   ID: 20255053
 */

#include "VipCustomer.h"

VipCustomer::VipCustomer(int newUserId, string newName, string newArea)
	:Customer(newUserId, newName, newArea)
{
}

// Converting constructor: builds a VIP from an existing Customer (keeps all its data).
VipCustomer::VipCustomer(const Customer& c)
	:Customer(c)
{
}

// Customer data plus the cashback.
void VipCustomer::displayInfo() const
{
	Customer::displayInfo();

	cout << "Cash Back EGP: " << cashbackEGP << endl;
}

string VipCustomer::getRole() const
{
	return "VIP";
}

// Override: 2 points for every 10 EGP.
int VipCustomer::calculatePoints(double amount) const
{
	int points = static_cast<int>(amount / 10) * 2;   // VIP: 2 points per 10 EGP
	return points;
}

// Override: normal recording, then adds 2% of the amount as cashback.
void VipCustomer::recordOrder(double amount)
{
	Customer::recordOrder(amount);
	cashbackEGP += amount * (0.02);
}

double VipCustomer::getCashBackEGP()
{
	return cashbackEGP;
}
