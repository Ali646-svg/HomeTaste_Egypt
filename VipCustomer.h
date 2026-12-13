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
#include "Customer.h"
// VipCustomer: a customer with cashback. Overrides the points rule (2 per 10 EGP) and recordOrder().
class VipCustomer : public Customer
{
private:
	double cashbackEGP = 0;
public:
	VipCustomer() = default;
	VipCustomer(int newUserId, string newName, string newArea);
	VipCustomer(const Customer& c);

	void displayInfo() const override;
	string getRole() const override;
	int calculatePoints(double amount) const override;
	void recordOrder(double amount) override;
	double getCashBackEGP();
};

