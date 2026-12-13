/*
 * HomeTaste Egypt - Homemade Food Delivery System (CS211 / SCS213, Version 4)
 * Team members:
 *   Name: Ali Hamza   ID: 20256012
 *   Name: Mohamed Hossam   ID: 20255010
 *   Name: Osama Mohamed   ID: 20255006
 *   Name: Mostafa Mohamed   ID: 20255049
 *   Name: Mohamed Hazem   ID: 20255053
 */

#include "Campaign.h"

// An invalid discount is replaced by 0 so the object is never in a bad state.
Campaign::Campaign(int newCampaignId, string newName, CampaignType newType, int newDefaultDiscountPercent)
	:campaignId(newCampaignId), name(newName), type(newType)
{
	// An invalid discount falls back to 0 so the object is never in a bad state.
	if (!setDefaultDiscountPercent(newDefaultDiscountPercent))
		defaultDiscountPercent = 0;
}

void Campaign::displayCampaign() const
{
	cout << "Campaign ID: " << campaignId << endl
		<< "Name: " << name << endl
		<< "Type: " << campaignToString(type) << endl
		<< "Default Discount: " << defaultDiscountPercent << "%" << endl;
}

int Campaign::getCampaignId() const
{
	return campaignId;
}

string Campaign::getName() const
{
	return name;
}

CampaignType Campaign::getType() const
{
	return type;
}

int Campaign::getDefaultDiscountPercent() const
{
	return defaultDiscountPercent;
}

void Campaign::setCampaignId(int newCampaignId)
{
	campaignId = newCampaignId;
}

void Campaign::setName(string newName)
{
	name = newName;
}

void Campaign::setType(CampaignType newType)
{
	type = newType;
}

// Accepts only 0 to 100. Returns false (and changes nothing) otherwise.
bool Campaign::setDefaultDiscountPercent(int newDefaultDiscountPercent)
{
	if (newDefaultDiscountPercent < 0 || newDefaultDiscountPercent > 100)
		return false;
	defaultDiscountPercent = newDefaultDiscountPercent;
	return true;
}
