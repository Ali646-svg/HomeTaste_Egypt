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
#include "DeliveryDetails.h"
using namespace std;
class Customer;
class Chef;
class Campaign;

// Order: one order. Owns its DeliveryDetails (composition) and points to a Customer,
// a Chef and a Campaign (aggregation: it never deletes them).
class Order{
private:
    int orderId=0;
    Customer* customer=nullptr;
    Chef* chef=nullptr;
    Campaign* campaign=nullptr;
    DeliveryDetails details;
    FoodCategory foodCategory;
    double orderValueEGP=0.0;
    int discountPercent=0;
    double customerRating=0.0;
    OrderStatus status=OrderStatus::PENDING;
    static int totalOrders;
public:
    Order(int orderId,Customer* customer,Chef* chef,Campaign* campaign,DeliveryDetails details,FoodCategory foodCategory,double orderValueEGP,int discountPercent);
    Order();
    double calculateDiscountAmount()const;
    double calculateFinalValue()const;
    void markDelivered(double rating,double deliveryTimeMin);
    void cancel();
    bool operator==(const Order& other)const;
    bool operator>(const Order& other)const;
    friend ostream& operator<<(ostream&out,const Order&c);
    static int getTotalOrders();
    int getOrderId()const;
    Customer* getCustomer()const;
    Chef* getChef()const;
    Campaign* getCampaign()const;
    DeliveryDetails getDeliveryDetails()const;
    FoodCategory getFoodCategory()const;
    double getOrderValueEGP()const;
    int getDiscountPercent()const;
    double getCustomerRating()const;
    OrderStatus getOrderStatus()const;
};