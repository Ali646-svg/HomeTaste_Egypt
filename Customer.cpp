/*
 * HomeTaste Egypt - Homemade Food Delivery System (CS211 / SCS213, Version 4)
 * Team members:
 *   Name: Ali Hamza   ID: 20256012
 *   Name: Mohamed Hossam   ID: 20255010
 *   Name: Osama Mohamed   ID: 20255006
 *   Name: Mostafa Mohamed   ID: 20255049
 *   Name: Mohamed Hazem   ID: 20255053
 */

#include "Customer.h"

Customer::Customer(int newUserId, string newName, string newArea)
	:User(newUserId, newName, newArea)
{
}

// Prints the customer data (called through a User pointer: polymorphism).
void Customer::displayInfo() const
{
	cout << "Name: " << name << endl
		<< "User Type: " << getRole() << endl
		<< "User ID: " << userId << endl
		<< "Area: " << area << endl;

	cout << "Orders Placed: " << ordersPlaced << endl
		<< "Loyalty Points: " << loyaltyPoints << endl
		<< "Total Spent EGP: " << totalSpentEGP << endl;
}

string Customer::getRole() const
{
	return "Customer";
}

// Regular rule: 1 point for every 10 EGP (whole points only).
int Customer::calculatePoints(double amount) const
{
	int points = static_cast<int>(amount / 10);   // whole points only
	return points;
}

// Adds the amount to the total spent, counts the order and adds the loyalty points.
void Customer::recordOrder(double amount)
{
	totalSpentEGP += amount;
	ordersPlaced++;
	loyaltyPoints += calculatePoints(amount);
}

// Total spent divided by orders placed (0 if there are no orders).
double Customer::getAverageSpend() const
{
	if (ordersPlaced == 0) return 0;
	else {
		double averageSpend = totalSpentEGP / ordersPlaced;
		return averageSpend;
	}
}

int Customer::getOrdersPlaced() const
{
	return ordersPlaced;
}

int Customer::getLoyaltyPoints() const
{
	return loyaltyPoints;
}

double Customer::getTotalSpentEGP() const
{
	return totalSpentEGP;
}
