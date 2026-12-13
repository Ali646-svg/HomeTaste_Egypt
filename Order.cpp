/*
 * HomeTaste Egypt - Homemade Food Delivery System (CS211 / SCS213, Version 4)
 * Team members:
 *   Name: Ali Hamza   ID: 20256012
 *   Name: Mohamed Hossam   ID: 20255010
 *   Name: Osama Mohamed   ID: 20255006
 *   Name: Mostafa Mohamed   ID: 20255049
 *   Name: Mohamed Hazem   ID: 20255053
 */

#include "Order.h"
#include "Customer.h"
#include "Chef.h"
#include "Campaign.h"
using namespace std;

int Order::totalOrders = 0;

Order::Order(int orderId, Customer *customer, Chef *chef, Campaign *campaign, DeliveryDetails details, FoodCategory foodCategory, double orderValueEGP, int discountPercent):orderId(orderId), customer(customer), chef(chef), campaign(campaign),
	details(details), foodCategory(foodCategory),orderValueEGP(orderValueEGP), discountPercent(discountPercent){
        totalOrders++;
    }

    Order::Order()
    {
        totalOrders++;
    }

// Discount amount = value * discountPercent / 100.
double Order::calculateDiscountAmount() const
{
    return orderValueEGP*(discountPercent/100.0);
}

// Final value = order value minus the discount amount (rule R7).
double Order::calculateFinalValue() const
{
    return orderValueEGP-(orderValueEGP*(discountPercent/100.0));
}

// Stores the rating and delivery time and sets the status to DELIVERED.
void Order::markDelivered(double rating, double deliveryTimeMin)
{
    customerRating=rating;
    details.setDeliveryTimeMin(deliveryTimeMin);
    status = OrderStatus::DELIVERED;
}

// Sets the status to CANCELLED (the controller checks that the order is PENDING first).
void Order::cancel()
{
    status = OrderStatus::CANCELLED;
}

// Same customer, same chef, same order value and same delivery details.
bool Order::operator==(const Order &other) const
{
    return customer==other.customer&& chef==other.chef&& orderValueEGP==other.orderValueEGP&& details==other.details;
}

// Compares the final values.
bool Order::operator>(const Order &other) const
{
    return calculateFinalValue() > other.calculateFinalValue();
}

int Order::getTotalOrders()
{
    return totalOrders;
}

int Order::getOrderId() const
{
    return orderId;
}

Customer *Order::getCustomer() const
{
    return customer;
}

Chef *Order::getChef() const
{
    return chef;
}

Campaign *Order::getCampaign() const
{
    return campaign;
}

DeliveryDetails Order::getDeliveryDetails() const
{
    return details;
}

FoodCategory Order::getFoodCategory() const
{
    return foodCategory;
}

double Order::getOrderValueEGP() const
{
    return orderValueEGP;
}

int Order::getDiscountPercent() const
{
    return discountPercent;
}

double Order::getCustomerRating() const
{
    return customerRating;
}

OrderStatus Order::getOrderStatus() const
{
    return status;
}

// Prints ID, customer, chef, category, discount, final value and status.
ostream &operator<<(ostream &out, const Order &c)
{
    out<< "orderId: " << c.orderId << endl
    << "Customer name: " << c.customer->getName() << endl
    << "Chef name: " << c.chef->getName() << endl
    << "Category: " << foodCategoryStatusToString(c.foodCategory) << endl 
    << "Discount: " << c.discountPercent << endl << "Final Value: " << c.calculateFinalValue() << endl 
    << "Order Status: " << orderStatusToString(c.status) << endl;
    return out;
}