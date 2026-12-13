/*
 * HomeTaste Egypt - Homemade Food Delivery System (CS211 / SCS213, Version 4)
 * Team members:
 *   Name: Ali Hamza   ID: 20256012
 *   Name: Mohamed Hossam   ID: 20255010
 *   Name: Osama Mohamed   ID: 20255006
 *   Name: Mostafa Mohamed   ID: 20255049
 *   Name: Mohamed Hazem   ID: 20255053
 */

#include "HomeTasteSystem.h"
#include <iostream>
#include <limits>

namespace {
    // Thrown when the input stream ends (for example Ctrl+Z / Ctrl+D or a closed pipe),
    // so the program exits cleanly instead of asking forever.
    struct InputEnded {};

    void clearInputStream() {
        if (std::cin.eof()) {
            throw InputEnded();
        }
        std::cin.clear();
        std::cin.ignore(10000, '\n');
    }

    bool isSpaceChar(char c) {
        return c == ' ' || c == '\t' || c == '\n' || c == '\r';
    }

    std::string toLowerCopy(const std::string& s) {
        std::string res = s;
        for (char& ch : res) {
            if (ch >= 'A' && ch <= 'Z') {
                ch = static_cast<char>(ch - 'A' + 'a');
            }
        }
        return res;
    }

    std::string trimCopy(const std::string& s) {
        size_t start = 0;
        while (start < s.size() && isSpaceChar(s[start])) {
            ++start;
        }
        size_t end = s.size();
        while (end > start && isSpaceChar(s[end - 1])) {
            --end;
        }
        return s.substr(start, end - start);
    }

    bool readInt(int& value) {
        if (!(std::cin >> value)) {
            clearInputStream();
            return false;
        }
        std::cin.ignore(10000, '\n');
        return true;
    }

    bool readDouble(double& value) {
        if (!(std::cin >> value)) {
            clearInputStream();
            return false;
        }
        std::cin.ignore(10000, '\n');
        return true;
    }

    std::string readLineNonEmpty(const std::string& prompt) {
        std::string line;
        while (true) {
            std::cout << prompt;
            if (!std::getline(std::cin, line)) {
                clearInputStream();
                continue;
            }
            line = trimCopy(line);
            if (!line.empty()) {
                return line;
            }
            std::cout << "Input cannot be empty. Please try again." << std::endl;
        }
    }

    WeatherCondition promptWeatherCondition() {
        while (true) {
            std::cout << "Select Weather Condition:" << std::endl
                      << "  1. CLEAR" << std::endl
                      << "  2. HOT" << std::endl
                      << "  3. DUSTY" << std::endl
                      << "Choice: ";
            int choice = 0;
            if (!readInt(choice)) {
                std::cout << "Invalid input. Please enter a number (1-3)." << std::endl;
                continue;
            }
            switch (choice) {
                case 1: return WeatherCondition::CLEAR;
                case 2: return WeatherCondition::HOT;
                case 3: return WeatherCondition::DUSTY;
                default:
                    std::cout << "Invalid choice. Please select 1, 2, or 3." << std::endl;
                    break;
            }
        }
    }

    FoodCategory promptFoodCategory() {
        while (true) {
            std::cout << "Select Food Category:" << std::endl
                      << "  1. KOSHARI" << std::endl
                      << "  2. MAHSHI" << std::endl
                      << "  3. SEAFOOD" << std::endl
                      << "Choice: ";
            int choice = 0;
            if (!readInt(choice)) {
                std::cout << "Invalid input. Please enter a number (1-3)." << std::endl;
                continue;
            }
            switch (choice) {
                case 1: return FoodCategory::KOSHARI;
                case 2: return FoodCategory::MAHSHI;
                case 3: return FoodCategory::SEAFOOD;
                default:
                    std::cout << "Invalid choice. Please select 1, 2, or 3." << std::endl;
                    break;
            }
        }
    }
}

void HomeTasteSystem::printCustomerInfo(const User* user) {
    if (user != nullptr) {
        user->displayInfo();
    }
}

HomeTasteSystem::HomeTasteSystem()
    : customers(nullptr),
      campaigns(nullptr),
      chefs(nullptr),
      orders(nullptr),
      customersCount(0),
      campaignsCount(0),
      chefsCount(0),
      ordersCount(0),
      nextCustomerId(1),
      nextChefId(1),
      nextCampaignId(1),
      nextOrderId(1) {

    customers = new Customer*[maxCustomers];
    campaigns = new Campaign*[maxCampaigns];
    chefs = new Chef*[maxChefs];
    orders = new Order*[maxOrders];

    for (int i = 0; i < maxCustomers; ++i) customers[i] = nullptr;
    for (int i = 0; i < maxCampaigns; ++i) campaigns[i] = nullptr;
    for (int i = 0; i < maxChefs; ++i) chefs[i] = nullptr;
    for (int i = 0; i < maxOrders; ++i) orders[i] = nullptr;

    // Initialize default campaigns: None (0%), Ramadan (15%), Eid (10%), Weekend (5%)
    campaigns[campaignsCount++] = new Campaign(nextCampaignId++, "No Campaign", CampaignType::NONE, 0);
    campaigns[campaignsCount++] = new Campaign(nextCampaignId++, "Ramadan Special", CampaignType::RAMADAN, 15);
    campaigns[campaignsCount++] = new Campaign(nextCampaignId++, "Eid Celebration", CampaignType::EID, 10);
    campaigns[campaignsCount++] = new Campaign(nextCampaignId++, "Weekend Offer", CampaignType::WEEKEND, 5);
}

HomeTasteSystem::~HomeTasteSystem() {
    for (int i = 0; i < ordersCount; ++i) {
        delete orders[i];
        orders[i] = nullptr;
    }
    delete[] orders;
    orders = nullptr;

    for (int i = 0; i < chefsCount; ++i) {
        delete chefs[i];
        chefs[i] = nullptr;
    }
    delete[] chefs;
    chefs = nullptr;

    for (int i = 0; i < campaignsCount; ++i) {
        delete campaigns[i];
        campaigns[i] = nullptr;
    }
    delete[] campaigns;
    campaigns = nullptr;

    for (int i = 0; i < customersCount; ++i) {
        delete customers[i];
        customers[i] = nullptr;
    }
    delete[] customers;
    customers = nullptr;
}

Customer* HomeTasteSystem::findCustomer(const std::string& name) const {
    std::string target = toLowerCopy(trimCopy(name));
    for (int i = 0; i < customersCount; ++i) {
        if (customers[i] != nullptr && toLowerCopy(trimCopy(customers[i]->getName())) == target) {
            return customers[i];
        }
    }
    return nullptr;
}

Customer* HomeTasteSystem::findCustomerById(int id) const {
    for (int i = 0; i < customersCount; ++i) {
        if (customers[i] != nullptr && customers[i]->getUserId() == id) {
            return customers[i];
        }
    }
    return nullptr;
}

Chef* HomeTasteSystem::findChef(const std::string& name) const {
    std::string target = toLowerCopy(trimCopy(name));
    for (int i = 0; i < chefsCount; ++i) {
        if (chefs[i] != nullptr && toLowerCopy(trimCopy(chefs[i]->getName())) == target) {
            return chefs[i];
        }
    }
    return nullptr;
}

Chef* HomeTasteSystem::findChefById(int id) const {
    for (int i = 0; i < chefsCount; ++i) {
        if (chefs[i] != nullptr && chefs[i]->getChefId() == id) {
            return chefs[i];
        }
    }
    return nullptr;
}

Order* HomeTasteSystem::findOrder(int orderId) const {
    for (int i = 0; i < ordersCount; ++i) {
        if (orders[i] != nullptr && orders[i]->getOrderId() == orderId) {
            return orders[i];
        }
    }
    return nullptr;
}

Campaign* HomeTasteSystem::findCampaign(CampaignType type) const {
    for (int i = 0; i < campaignsCount; ++i) {
        if (campaigns[i] != nullptr && campaigns[i]->getType() == type) {
            return campaigns[i];
        }
    }
    return nullptr;
}

Campaign* HomeTasteSystem::findCampaignById(int campaignId) const {
    for (int i = 0; i < campaignsCount; ++i) {
        if (campaigns[i] != nullptr && campaigns[i]->getCampaignId() == campaignId) {
            return campaigns[i];
        }
    }
    return nullptr;
}

void HomeTasteSystem::registerCustomer() {
    std::string name = readLineNonEmpty("Enter customer name: ");
    std::string area = readLineNonEmpty("Enter customer area: ");
    std::string typeStr = readLineNonEmpty("Enter customer type (Regular or VIP): ");
    registerCustomer(name, area, typeStr);
}

void HomeTasteSystem::registerCustomer(const std::string& name, const std::string& area, const std::string& registrationType) {
    // C3: System full
    if (customersCount >= maxCustomers) {
        std::cout << "Error: Customer capacity is full. Cannot register new customer." << std::endl;
        return;
    }

    std::string cleanName = trimCopy(name);
    std::string cleanArea = trimCopy(area);
    std::string lowerType = toLowerCopy(trimCopy(registrationType));

    // R1: Unique names
    if (findCustomer(cleanName) != nullptr) {
        std::cout << "Error: A customer with the name \"" << cleanName << "\" already exists." << std::endl;
        return;
    }

    if (lowerType != "regular" && lowerType != "vip") {
        std::cout << "Error: Invalid customer type. Please choose Regular or VIP." << std::endl;
        return;
    }

    int id = nextCustomerId++;
    Customer* newCustomer = nullptr;
    if (lowerType == "vip") {
        newCustomer = new VipCustomer(id, cleanName, cleanArea);
    } else {
        newCustomer = new Customer(id, cleanName, cleanArea);
    }

    customers[customersCount++] = newCustomer;
    std::cout << "Customer registered successfully with ID: " << id << " (" << newCustomer->getRole() << ")." << std::endl;
}

void HomeTasteSystem::registerChef() {
    std::string name = readLineNonEmpty("Enter chef name: ");
    FoodCategory specialty = promptFoodCategory();
    registerChef(name, specialty);
}

void HomeTasteSystem::registerChef(const std::string& name, FoodCategory specialty) {
    // C3: System full
    if (chefsCount >= maxChefs) {
        std::cout << "Error: Chef capacity is full. Cannot register new chef." << std::endl;
        return;
    }

    std::string cleanName = trimCopy(name);

    // R1: Unique names
    if (findChef(cleanName) != nullptr) {
        std::cout << "Error: A chef with the name \"" << cleanName << "\" already exists." << std::endl;
        return;
    }

    int id = nextChefId++;
    Chef* newChef = new Chef(id, cleanName, specialty);
    chefs[chefsCount++] = newChef;
    std::cout << "Chef registered successfully with ID: " << id << "." << std::endl;
}

void HomeTasteSystem::placeOrder() {
    // C3: System full
    if (ordersCount >= maxOrders) {
        std::cout << "Error: Order capacity is full. Cannot place new order." << std::endl;
        return;
    }

    int customerId = 0;
    std::cout << "Enter Customer ID: ";
    if (!readInt(customerId)) {
        std::cout << "Invalid Customer ID input." << std::endl;
        return;
    }
    Customer* customer = findCustomerById(customerId);
    if (customer == nullptr) {
        std::cout << "Error: Customer with ID " << customerId << " not found." << std::endl;
        return;
    }

    int chefId = 0;
    std::cout << "Enter Chef ID: ";
    if (!readInt(chefId)) {
        std::cout << "Invalid Chef ID input." << std::endl;
        return;
    }
    Chef* chef = findChefById(chefId);
    if (chef == nullptr) {
        std::cout << "Error: Chef with ID " << chefId << " not found." << std::endl;
        return;
    }

    viewCampaigns();
    int campaignId = 0;
    std::cout << "Enter Campaign ID: ";
    if (!readInt(campaignId)) {
        std::cout << "Invalid Campaign ID input." << std::endl;
        return;
    }
    Campaign* campaign = findCampaignById(campaignId);
    if (campaign == nullptr) {
        std::cout << "Error: Campaign with ID " << campaignId << " not found." << std::endl;
        return;
    }

    std::string area = readLineNonEmpty("Enter delivery area (Dokki, New Cairo, Shubra, Sheikh Zayed, Heliopolis): ");
    WeatherCondition weather = promptWeatherCondition();
    FoodCategory category = promptFoodCategory();

    double orderValue = 0.0;
    std::cout << "Enter Order Value (EGP): ";
    if (!readDouble(orderValue)) {
        std::cout << "Invalid order value input." << std::endl;
        return;
    }

    // R2: Positive value
    if (orderValue <= 0.0) {
        std::cout << "Error: Order value must be greater than zero." << std::endl;
        return;
    }

    // Safety limit: a very large value would overflow the whole-number loyalty points.
    if (orderValue > 1000000.0) {
        std::cout << "Error: Order value is too large (maximum is 1000000 EGP)." << std::endl;
        return;
    }

    double deliveryTimeMin = 0.0;
    std::cout << "Enter estimated delivery time (minutes, > 0): ";
    if (!readDouble(deliveryTimeMin)) {
        std::cout << "Invalid delivery time input." << std::endl;
        return;
    }

    // R4: Valid delivery data
    DeliveryDetails details(area, weather, deliveryTimeMin);
    if (!details.isValid() || deliveryTimeMin <= 0.0) {
        std::cout << "Error: Invalid delivery details. Area must be one of: Dokki, New Cairo, Shubra, Sheikh Zayed, Heliopolis, and time must be > 0." << std::endl;
        return;
    }

    int discountInput = 0;
    std::cout << "Enter discount percent (0-100, or -1 to use campaign default): ";
    if (!readInt(discountInput)) {
        std::cout << "Invalid discount input." << std::endl;
        return;
    }

    int finalDiscount = discountInput;
    if (discountInput < 0) {
        finalDiscount = campaign->getDefaultDiscountPercent();
    }

    // R3: Discount from 0 to 100
    if (finalDiscount < 0 || finalDiscount > 100) {
        std::cout << "Error: Discount percentage must be between 0 and 100." << std::endl;
        return;
    }

    int orderId = nextOrderId++;
    Order* newOrder = new Order(
        orderId,
        customer,
        chef,
        campaign,
        details,
        category,
        orderValue,
        finalDiscount
    );

    // R9: Add order to chef's order book using +=
    int bookBefore = chef->getOrderCount();
    *chef += newOrder;
    if (chef->getOrderCount() == bookBefore) {
        std::cout << "Error: Could not add order to chef's order book." << std::endl;
        delete newOrder;
        --nextOrderId;
        return;
    }

    orders[ordersCount++] = newOrder;
    std::cout << "Order placed successfully! Order ID: " << orderId
              << ", Final Value: " << newOrder->calculateFinalValue() << " EGP." << std::endl;
}

void HomeTasteSystem::deliverOrder() {
    int orderId = 0;
    std::cout << "Enter Order ID to deliver: ";
    if (!readInt(orderId)) {
        std::cout << "Invalid Order ID input." << std::endl;
        return;
    }

    Order* order = findOrder(orderId);
    if (order == nullptr) {
        std::cout << "Error: Order with ID " << orderId << " not found." << std::endl;
        return;
    }

    double deliveryTime = 0.0;
    std::cout << "Enter actual delivery time (minutes): ";
    if (!readDouble(deliveryTime)) {
        std::cout << "Invalid delivery time input." << std::endl;
        return;
    }

    double rating = 0.0;
    std::cout << "Enter customer rating (1.0 to 5.0): ";
    if (!readDouble(rating)) {
        std::cout << "Invalid rating input." << std::endl;
        return;
    }

    // R4: Valid delivery data
    if (deliveryTime <= 0.0 || rating < 1.0 || rating > 5.0) {
        std::cout << "Error: Delivery time must be > 0 and rating must be between 1.0 and 5.0." << std::endl;
        return;
    }

    // R5 & R6: Only PENDING orders can be delivered once
    if (order->getOrderStatus() != OrderStatus::PENDING) {
        std::cout << "Error: Only PENDING orders can be delivered. Current status cannot be changed." << std::endl;
        return;
    }

    DeliveryDetails updatedDetails = order->getDeliveryDetails();
    updatedDetails.setDeliveryTimeMin(deliveryTime);
    if (!updatedDetails.isValid()) {
        std::cout << "Error: Delivery area is not valid." << std::endl;
        return;
    }

    order->markDelivered(rating, deliveryTime);

    double finalAmount = order->calculateFinalValue();

    // R6 & R10: Update chef once
    if (order->getChef() != nullptr) {
        order->getChef()->recordDelivery(finalAmount, rating);
    }

    // R6 & R8: Update customer once through polymorphic virtual recordOrder()
    if (order->getCustomer() != nullptr) {
        order->getCustomer()->recordOrder(finalAmount);
    }

    std::cout << "Order #" << orderId << " marked as DELIVERED." << std::endl;
}

void HomeTasteSystem::cancelOrder() {
    int orderId = 0;
    std::cout << "Enter Order ID to cancel: ";
    if (!readInt(orderId)) {
        std::cout << "Invalid Order ID input." << std::endl;
        return;
    }

    Order* order = findOrder(orderId);
    if (order == nullptr) {
        std::cout << "Error: Order with ID " << orderId << " not found." << std::endl;
        return;
    }

    // R5: Only PENDING orders can be cancelled
    if (order->getOrderStatus() != OrderStatus::PENDING) {
        std::cout << "Error: Cannot cancel an order that is already DELIVERED or CANCELLED." << std::endl;
        return;
    }

    order->cancel();

    // R9: Remove cancelled order from chef's order book with -=
    if (order->getChef() != nullptr) {
        (*(order->getChef())) -= order;
    }

    std::cout << "Order #" << orderId << " has been CANCELLED." << std::endl;
}

void HomeTasteSystem::compareOrders() const {
    int id1 = 0;
    int id2 = 0;

    std::cout << "Enter first Order ID: ";
    if (!readInt(id1)) {
        std::cout << "Invalid first Order ID input." << std::endl;
        return;
    }

    std::cout << "Enter second Order ID: ";
    if (!readInt(id2)) {
        std::cout << "Invalid second Order ID input." << std::endl;
        return;
    }

    Order* first = findOrder(id1);
    Order* second = findOrder(id2);

    if (first == nullptr || second == nullptr) {
        std::cout << "Error: One or both orders were not found." << std::endl;
        return;
    }

    if ((*first) > (*second)) {
        std::cout << "Order #" << first->getOrderId()
                  << " has a larger final value (" << first->calculateFinalValue()
                  << " EGP) than Order #" << second->getOrderId()
                  << " (" << second->calculateFinalValue() << " EGP)." << std::endl;
    } else if ((*second) > (*first)) {
        std::cout << "Order #" << second->getOrderId()
                  << " has a larger final value (" << second->calculateFinalValue()
                  << " EGP) than Order #" << first->getOrderId()
                  << " (" << first->calculateFinalValue() << " EGP)." << std::endl;
    } else {
        std::cout << "Both Order #" << first->getOrderId()
                  << " and Order #" << second->getOrderId()
                  << " have the same final value (" << first->calculateFinalValue() << " EGP)." << std::endl;
    }
}

void HomeTasteSystem::viewCampaigns() const {
    std::cout << std::endl << "--- Campaigns ---" << std::endl;
    if (campaignsCount == 0) {
        std::cout << "No campaigns available." << std::endl;
        return;
    }
    for (int i = 0; i < campaignsCount; ++i) {
        if (campaigns[i] != nullptr) {
            campaigns[i]->displayCampaign();
        }
    }
}

void HomeTasteSystem::viewChefs() const {
    std::cout << std::endl << "--- Chefs ---" << std::endl;
    if (chefsCount == 0) {
        std::cout << "No chefs registered." << std::endl;
        return;
    }
    for (int i = 0; i < chefsCount; ++i) {
        if (chefs[i] != nullptr) {
            std::cout << *(chefs[i]) << std::endl;
        }
    }
}

void HomeTasteSystem::viewOrders() const {
    std::cout << std::endl << "--- Orders ---" << std::endl;
    if (ordersCount == 0) {
        std::cout << "No orders placed." << std::endl;
        return;
    }
    for (int i = 0; i < ordersCount; ++i) {
        if (orders[i] != nullptr) {
            std::cout << *(orders[i]) << std::endl;
        }
    }
}

void HomeTasteSystem::displayAllCustomers() const {
    std::cout << std::endl << "--- All Customers ---" << std::endl;
    if (customersCount == 0) {
        std::cout << "No customers registered." << std::endl;
        return;
    }
    for (int i = 0; i < customersCount; ++i) {
        const User* basePtr = customers[i];
        printCustomerInfo(basePtr);
    }
}

void HomeTasteSystem::runMenu() {
    try {
    while (true) {
        std::cout << std::endl << "========== HomeTaste Egypt Menu ==========" << std::endl
                  << "1. Register Customer" << std::endl
                  << "2. Register Chef" << std::endl
                  << "3. Place New Order" << std::endl
                  << "4. Deliver an Order" << std::endl
                  << "5. Cancel an Order" << std::endl
                  << "6. Compare Two Orders" << std::endl
                  << "7. View Campaigns" << std::endl
                  << "8. View Chefs" << std::endl
                  << "9. View Orders" << std::endl
                  << "10. View All Customers" << std::endl
                  << "11. Exit" << std::endl
                  << "Enter choice: ";

        int choice = 0;
        if (!(std::cin >> choice)) {
            clearInputStream();
            choice = 0;
            std::cout << "Invalid input. Please enter a number from 1 to 11." << std::endl;
            continue;
        }
        std::cin.ignore(10000, '\n');

        switch (choice) {
            case 1: registerCustomer(); break;
            case 2: registerChef(); break;
            case 3: placeOrder(); break;
            case 4: deliverOrder(); break;
            case 5: cancelOrder(); break;
            case 6: compareOrders(); break;
            case 7: viewCampaigns(); break;
            case 8: viewChefs(); break;
            case 9: viewOrders(); break;
            case 10: displayAllCustomers(); break;
            case 11:
                std::cout << "Exiting HomeTaste Egypt. Cleaning up memory..." << std::endl;
                return;
            default:
                std::cout << "Invalid choice. Please select an option between 1 and 11." << std::endl;
                break;
        }
    }
    } catch (const InputEnded&) {
        std::cout << std::endl << "Input ended. Exiting HomeTaste Egypt. Cleaning up memory..." << std::endl;
    }
}
