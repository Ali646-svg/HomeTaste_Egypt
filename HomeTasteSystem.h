/*
 * HomeTaste Egypt - Homemade Food Delivery System (CS211 / SCS213, Version 4)
 * Team members:
 *   Name: Ali Hamza   ID: 20256012
 *   Name: Mohamed Hossam   ID: 20255010
 *   Name: Osama Mohamed   ID: 20255006
 *   Name: Mostafa Mohamed   ID: 20255049
 *   Name: Mohamed Hazem   ID: 20255053
 */

#ifndef HOMETASTESYSTEM_H
#define HOMETASTESYSTEM_H

#include <string>
#include "Enums.h"
#include "User.h"
#include "Customer.h"
#include "VipCustomer.h"
#include "Chef.h"
#include "Campaign.h"
#include "Order.h"

// HomeTasteSystem: the controller. Owns every Customer, Chef, Campaign and Order,
// validates all business rules and runs the console menu.
class HomeTasteSystem {
private:
    static const int maxCustomers = 1000;
    static const int maxCampaigns = 50;
    static const int maxChefs = 100;
    static const int maxOrders = 5000;

    Customer** customers;
    Campaign** campaigns;
    Chef** chefs;
    Order** orders;

    int customersCount;
    int campaignsCount;
    int chefsCount;
    int ordersCount;

    int nextCustomerId;
    int nextChefId;
    int nextCampaignId;
    int nextOrderId;

    static void printCustomerInfo(const User* user);

public:
    HomeTasteSystem();
    ~HomeTasteSystem();

    // Prevent accidental shallow copying of the controller
    HomeTasteSystem(const HomeTasteSystem&) = delete;
    HomeTasteSystem& operator=(const HomeTasteSystem&) = delete;

    // Finder functions (return nullptr if not found)
    Customer* findCustomer(const std::string& name) const;
    Customer* findCustomerById(int id) const;
    Chef* findChef(const std::string& name) const;
    Chef* findChefById(int id) const;
    Order* findOrder(int orderId) const;
    Campaign* findCampaign(CampaignType type) const;
    Campaign* findCampaignById(int campaignId) const;

    // Registration & Menu actions
    void registerCustomer();
    void registerCustomer(const std::string& name, const std::string& area, const std::string& registrationType);

    void registerChef();
    void registerChef(const std::string& name, FoodCategory specialty);

    void placeOrder();
    void deliverOrder();
    void cancelOrder();
    void compareOrders() const;
    void viewCampaigns() const;
    void viewChefs() const;
    void viewOrders() const;
    void displayAllCustomers() const;

    void runMenu();
};

#endif // HOMETASTESYSTEM_H
