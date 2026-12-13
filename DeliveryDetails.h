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

// DeliveryDetails: value class (area, weather, delivery time) stored inside every Order (composition).
class DeliveryDetails
{
private:
	string area = "Unknown";
	WeatherCondition weather = WeatherCondition::CLEAR;
	double deliveryTimeMin = 0.0;
public:
	DeliveryDetails() = default;
	DeliveryDetails(string newArea, WeatherCondition newWeather, double newDeliveryTimeMin);

	bool isValid() const;
	bool operator==(const DeliveryDetails& d) const;
	string toString() const;
	
	string getArea() const;
	WeatherCondition getWeather() const;
	double getDeliveryTimeMin() const;
	
	void setArea(string area);
	void setWeather(WeatherCondition weather);
	void setDeliveryTimeMin(double deliveryTimeMin);
};

