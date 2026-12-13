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
#include "User.h"

// Customer: a normal customer. Tracks orders placed, loyalty points and total spent.
// calculatePoints() and recordOrder() are virtual so VipCustomer can change the rules.
class Customer : public User
{
private:
	int ordersPlaced = 0;
	int loyaltyPoints = 0;
	double totalSpentEGP = 0.0;
public:
	Customer() = default;
	Customer(int newUserId, string newName, string newArea);

	void displayInfo() const override;
	string getRole() const override;

	virtual int calculatePoints(double amount) const;
	virtual void recordOrder(double amount);

	double getAverageSpend() const;

	int getOrdersPlaced() const;
	int getLoyaltyPoints() const;
	double getTotalSpentEGP() const;

};

