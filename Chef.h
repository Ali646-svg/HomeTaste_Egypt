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
#include "Enums.h"

using namespace std;

class Order;

// Chef: a home chef. Owns a dynamic array (order book) of Order pointers that doubles when full.
// The orders themselves belong to HomeTasteSystem, so the chef never deletes them.
class Chef
{
private:
    int chefId = 0;
    string name = "Unknown";
    FoodCategory specialty = FoodCategory::KOSHARI;

    int completedOrders = 0;
    double cumulativeRating = 0.0;
    double totalEarningsEGP = 0.0;

    Order** orderBook = nullptr;
    int orderCount = 0;
    int orderCapacity = 2;

public:
    Chef();
    Chef(int chefId, string name, FoodCategory specialty);

    Chef(const Chef& other);
    Chef& operator=(const Chef& other);
    ~Chef();

    bool addOrder(Order* order);
    bool removeOrder(Order* order);

    Chef& operator+=(Order* order);
    Chef& operator-=(Order* order);

    void recordDelivery(double netAmount, double rating);
    double getAverageRating() const;

    void displayChef() const;
    friend ostream& operator<<(ostream& out, const Chef& chef);

    int getChefId() const;
    string getName() const;
    FoodCategory getSpecialty() const;
    int getCompletedOrders() const;
    double getTotalEarningsEGP() const;
    int getOrderCount() const;
};
