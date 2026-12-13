/*
 * HomeTaste Egypt - Homemade Food Delivery System (CS211 / SCS213, Version 4)
 * Team members:
 *   Name: Ali Hamza   ID: 20256012
 *   Name: Mohamed Hossam   ID: 20255010
 *   Name: Osama Mohamed   ID: 20255006
 *   Name: Mostafa Mohamed   ID: 20255049
 *   Name: Mohamed Hazem   ID: 20255053
 */

#include <iostream>
#include "HomeTasteSystem.h"

// main only creates the controller and runs the menu.
// All objects are owned by HomeTasteSystem and freed in its destructor.
int main()
{
	HomeTasteSystem system;
	system.runMenu();
	return 0;
}
