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

// The four enumerations of the project, each with a "to text" and an "int to enum" helper below.
enum class WeatherCondition {CLEAR, HOT, DUSTY};
enum class CampaignType {NONE, RAMADAN, EID,WEEKEND};
enum class OrderStatus {PENDING, DELIVERED, CANCELLED};
enum class FoodCategory {KOSHARI, MAHSHI,SEAFOOD};


inline string weatherToString(WeatherCondition w)
{
    switch (w) {
    case WeatherCondition::CLEAR:
        return "CLEAR";
    case WeatherCondition::HOT: 
        return "HOT";
    case WeatherCondition::DUSTY: 
        return "DUSTY";
    }
    return "UNKNOWN";
}

inline string campaignToString(CampaignType c)
{
    switch (c) {
    case CampaignType::NONE: 
        return "NONE";
    case CampaignType::RAMADAN: 
        return "RAMADAN";
    case CampaignType::EID: 
        return "EID";
    case CampaignType::WEEKEND: 
        return "WEEKEND";
    }
    return "UNKNOWN";
}

inline string orderStatusToString(OrderStatus o)
{
    switch (o) {
    case OrderStatus::PENDING: 
        return "PENDING";
    case OrderStatus::DELIVERED:   
        return "DELIVERED";
    case OrderStatus::CANCELLED: 
        return "CANCELLED";
    }
    return "UNKNOWN";
}

inline string foodCategoryStatusToString(FoodCategory f)
{
    switch (f) {
    case FoodCategory::KOSHARI: 
        return "KOSHARI";
    case FoodCategory::MAHSHI: 
        return "MAHSHI";
    case FoodCategory::SEAFOOD: 
        return "SEAFOOD";
    }
    return "UNKNOWN";
}

inline WeatherCondition intToWeatherCondition(int n) {
    switch (n) {
    case 1: 
        return WeatherCondition::HOT;
    case 2: 
        return WeatherCondition::CLEAR;
    case 3: 
        return WeatherCondition::DUSTY;
    }
    return WeatherCondition::CLEAR;
}

inline FoodCategory intToFoodCategory(int n) {
    switch (n) {
    case 1: 
        return FoodCategory::MAHSHI;
    case 2: 
        return FoodCategory::KOSHARI;
    case 3: 
        return FoodCategory::SEAFOOD;
    }
    return FoodCategory::MAHSHI;
}

inline OrderStatus intToOrderStatus(int n) {
    switch (n) {
    case 1: 
        return OrderStatus::PENDING;
    case 2: return OrderStatus::DELIVERED;
    case 3: return OrderStatus::CANCELLED;
    }
    return OrderStatus::PENDING;
}

inline CampaignType intToCampaignType(int n) {
    switch (n) {
    case 1: 
        return CampaignType::NONE;
    case 2: 
        return CampaignType::RAMADAN;
    case 3: 
        return CampaignType::EID;
    case 4: 
        return CampaignType::WEEKEND;
    }
    return CampaignType::NONE;
}