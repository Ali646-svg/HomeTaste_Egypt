/*
 * HomeTaste Egypt - Homemade Food Delivery System (CS211 / SCS213, Version 4)
 * Team members:
 *   Name: Ali Hamza   ID: 20256012
 *   Name: Mohamed Hossam   ID: 20255010
 *   Name: Osama Mohamed   ID: 20255006
 *   Name: Mostafa Mohamed   ID: 20255049
 *   Name: Mohamed Hazem   ID: 20255053
 */

#include "Chef.h"
#include "Order.h"

Chef::Chef()
{
    orderBook = new Order*[orderCapacity]{};
}

Chef::Chef(int chefId, string name, FoodCategory specialty)
{
    this->chefId = chefId;
    this->name = name;
    this->specialty = specialty;

    orderBook = new Order*[orderCapacity]{};
}

// Copy constructor: deep copy of the pointer array (the orders themselves are shared, not copied).
Chef::Chef(const Chef& other)
{
    chefId = other.chefId;
    name = other.name;
    specialty = other.specialty;

    completedOrders = other.completedOrders;
    cumulativeRating = other.cumulativeRating;
    totalEarningsEGP = other.totalEarningsEGP;

    orderCount = other.orderCount;
    orderCapacity = other.orderCapacity;

    orderBook = new Order*[orderCapacity]{};

    for (int i = 0; i < orderCount; i++)
    {
        orderBook[i] = other.orderBook[i];
    }
}

// Assignment: self-check first, build the new array, then free the old one.
Chef& Chef::operator=(const Chef& other)
{
    if (this == &other)
    {
        return *this;
    }

    Order** newOrderBook = new Order*[other.orderCapacity]{};

    for (int i = 0; i < other.orderCount; i++)
    {
        newOrderBook[i] = other.orderBook[i];
    }

    delete[] orderBook;

    chefId = other.chefId;
    name = other.name;
    specialty = other.specialty;

    completedOrders = other.completedOrders;
    cumulativeRating = other.cumulativeRating;
    totalEarningsEGP = other.totalEarningsEGP;

    orderCount = other.orderCount;
    orderCapacity = other.orderCapacity;
    orderBook = newOrderBook;

    return *this;
}

// Destructor: delete[] the array only. The orders belong to the controller.
Chef::~Chef()
{
    delete[] orderBook;
    orderBook = nullptr;
}

// Adds an order to the book. Returns false for nullptr or a duplicate. Doubles the array when full.
bool Chef::addOrder(Order* order)
{
    if (order == nullptr)
    {
        return false;
    }

    for (int i = 0; i < orderCount; i++)
    {
        if (orderBook[i] == order)
        {
            return false;
        }
    }

    if (orderCount == orderCapacity)
    {
        int newCapacity = orderCapacity * 2;
        Order** newOrderBook = new Order*[newCapacity]{};

        for (int i = 0; i < orderCount; i++)
        {
            newOrderBook[i] = orderBook[i];
        }

        delete[] orderBook;
        orderBook = newOrderBook;
        orderCapacity = newCapacity;
    }

    orderBook[orderCount] = order;
    orderCount++;

    return true;
}

// Removes an order and shifts the remaining pointers left. Returns false if it is not in the book.
bool Chef::removeOrder(Order* order)
{
    if (order == nullptr)
    {
        return false;
    }

    for (int i = 0; i < orderCount; i++)
    {
        if (orderBook[i] == order)
        {
            for (int j = i; j < orderCount - 1; j++)
            {
                orderBook[j] = orderBook[j + 1];
            }

            orderCount--;
            orderBook[orderCount] = nullptr;

            return true;
        }
    }

    return false;
}

// chef += order  (calls addOrder)
Chef& Chef::operator+=(Order* order)
{
    addOrder(order);
    return *this;
}

// chef -= order  (calls removeOrder)
Chef& Chef::operator-=(Order* order)
{
    removeOrder(order);
    return *this;
}

// Records one delivered order: one more completed order, adds earnings and rating.
void Chef::recordDelivery(double netAmount, double rating)
{
    if (netAmount < 0 || rating < 1.0 || rating > 5.0)
    {
        return;
    }

    completedOrders++;
    totalEarningsEGP += netAmount;
    cumulativeRating += rating;
}

// Average rating of completed orders (0 when there are none).
double Chef::getAverageRating() const
{
    if (completedOrders == 0)
    {
        return 0.0;
    }

    return cumulativeRating / completedOrders;
}

void Chef::displayChef() const
{
    cout << *this;
}

// Prints the chef data and the IDs of all orders in the book.
ostream& operator<<(ostream& out, const Chef& chef)
{
    out << "Chef ID: " << chef.chefId << endl;
    out << "Name: " << chef.name << endl;
    out << "Specialty: "
        << foodCategoryStatusToString(chef.specialty) << endl;
    out << "Completed Orders: " << chef.completedOrders << endl;
    out << "Average Rating: " << chef.getAverageRating() << endl;
    out << "Total Earnings: " << chef.totalEarningsEGP << " EGP" << endl;
    out << "Orders in Order Book: ";

    if (chef.orderCount == 0)
    {
        out << "No orders";
    }
    else
    {
        bool firstOrder = true;

        for (int i = 0; i < chef.orderCount; i++)
        {
            if (chef.orderBook[i] != nullptr)
            {
                if (!firstOrder)
                {
                    out << ", ";
                }

                out << chef.orderBook[i]->getOrderId();
                firstOrder = false;
            }
        }
    }

    out << endl;
    return out;
}

int Chef::getChefId() const
{
    return chefId;
}

string Chef::getName() const
{
    return name;
}

FoodCategory Chef::getSpecialty() const
{
    return specialty;
}

int Chef::getCompletedOrders() const
{
    return completedOrders;
}

double Chef::getTotalEarningsEGP() const
{
    return totalEarningsEGP;
}

int Chef::getOrderCount() const
{
    return orderCount;
}
