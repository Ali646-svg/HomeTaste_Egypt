/*
 * HomeTaste Egypt - Homemade Food Delivery System (CS211 / SCS213, Version 4)
 * Team members:
 *   Name: Ali Hamza   ID: 20256012
 *   Name: Mohamed Hossam   ID: 20255010
 *   Name: Osama Mohamed   ID: 20255006
 *   Name: Mostafa Mohamed   ID: 20255049
 *   Name: Mohamed Hazem   ID: 20255053
 */

#include "DeliveryDetails.h"
#include <string>
#include "Enums.h"

DeliveryDetails::DeliveryDetails(string newArea, WeatherCondition newWeather, double newDeliveryTimeMin)
	:area(newArea), weather(newWeather), deliveryTimeMin(newDeliveryTimeMin)
{
}

// True when the area is one of the five known areas.
bool DeliveryDetails::isValid() const
{
	return area == "Dokki" || 
		area == "New Cairo" ||
		area == "Shubra" ||
		area == "Sheikh Zayed" || 
		area == "Heliopolis";
}

// Equal when the area and the weather are the same.
bool DeliveryDetails::operator==(const DeliveryDetails& d) const
{
	return area == d.area && weather == d.weather;
}

// Builds text such as "Shubra, DUSTY, 64.2 min" (time rounded to 1 decimal place).
string DeliveryDetails::toString() const
{
	int tenths = static_cast<int>(deliveryTimeMin * 10 + 0.5);   // 64.2 -> 642
	return area + ", " + weatherToString(weather) + ", "
		+ to_string(tenths / 10) + "." + to_string(tenths % 10) + " min";
}

string DeliveryDetails::getArea() const
{
	return area;
}

WeatherCondition DeliveryDetails::getWeather() const
{
	return weather;
}

double DeliveryDetails::getDeliveryTimeMin() const
{
	return deliveryTimeMin;
}

void DeliveryDetails::setArea(string area)
{
	this->area = area;
}

void DeliveryDetails::setWeather(WeatherCondition weather)
{
	this->weather = weather;
}

void DeliveryDetails::setDeliveryTimeMin(double deliveryTimeMin)
{
	this->deliveryTimeMin = deliveryTimeMin;
}
