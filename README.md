# HomeTaste Egypt – Homemade Food Delivery System

A console-based food delivery application written in C++ that connects customers with home chefs in Egypt. Built as a university project for the CS211 / SCS213 course (Cairo University).

## Features

- Register customers (regular or VIP) and home chefs
- Chefs specialize in a food category: Koshari, Mahshi, or Seafood
- Place, deliver, and cancel orders
- Delivery details per order: area, weather (Clear, Hot, Dusty), and delivery time
- Seasonal campaign discounts: Ramadan, Eid, and Weekend
- Loyalty points for customers; VIP customers earn points under different rules and get cashback
- Customer ratings for chefs, with earnings tracking per chef
- Compare two orders
- View all customers, chefs, orders, and campaigns

## Object-Oriented Design

| Class | Purpose |
|---|---|
| `User` | Abstract base class (id, name, area) |
| `Customer` | Regular customer; tracks orders, loyalty points, total spent |
| `VipCustomer` | Inherits from `Customer`; overrides points rules and adds cashback |
| `Chef` | Home chef with specialty, rating, earnings, and a dynamic order book |
| `Campaign` | Seasonal campaign with a default discount percentage |
| `Order` | One order; owns its `DeliveryDetails` and links to customer, chef, and campaign |
| `DeliveryDetails` | Area, weather, and delivery time stored inside each order |
| `HomeTasteSystem` | Controller that owns all objects, validates rules, and runs the menu |
| `Enums.h` | Enumerations for weather, campaign type, order status, and food category |

**Concepts used:** inheritance, polymorphism (virtual functions), abstract classes, composition and aggregation, operator overloading, copy constructor / assignment operator / destructor, dynamic memory management, static members, and enum classes.

## Class Diagram

![Class Diagram](UML_Class_Diagram_HomeTaste_Egypt.jpg)

## How to Run

Requires a C++ compiler (g++ or Visual Studio).

```bash
g++ *.cpp -o HomeTaste
./HomeTaste
```

In Visual Studio, create a new C++ console project, add all the `.h` and `.cpp` files, and run.

## Team

| Name | ID |
|---|---|
| Ali Hamza (Team Leader) | 20256012 |
| Mohamed Hossam | 20255010 |
| Osama Mohamed | 20255006 |
| Mostafa Mohamed | 20255049 |
| Mohamed Hazem | 20255053 |

**My contribution (Ali Hamza):** led the team, designed the UML class diagram, and implemented the `User`, `Customer`, and `VipCustomer` classes and the project enumerations.
