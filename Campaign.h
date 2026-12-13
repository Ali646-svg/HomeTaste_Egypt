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

// Campaign: catalogue entry with a name, a type and a default discount percent (0 to 100).
class Campaign
{
private:
	int campaignId = 0;
	string name = "Unnamed Campaign";
	CampaignType type = CampaignType::NONE;
	int defaultDiscountPercent = 0;	// always kept between 0 and 100
public:
	Campaign() = default;
	Campaign(int newCampaignId, string newName, CampaignType newType, int newDefaultDiscountPercent);

	void displayCampaign() const;

	int getCampaignId() const;
	string getName() const;
	CampaignType getType() const;
	int getDefaultDiscountPercent() const;

	void setCampaignId(int newCampaignId);
	void setName(string newName);
	void setType(CampaignType newType);
	bool setDefaultDiscountPercent(int newDefaultDiscountPercent);	// false (and no change) if outside 0..100
};
