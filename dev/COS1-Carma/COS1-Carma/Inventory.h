#pragma once
#include "GrandHelper.h"
#include <string.h>
#include <vector>


// Inventoru for classes
class Inventory {
private:

	std::string name;
	std::string description;
	std::string itemType;
	int effectValue;
	int quantity;
	int price;

public:

	// Constructor with safe default variables
	Inventory(std::string nameI = "No Item", std::string descriptionI = "No Description", std::string itemType = "No Item", 
		int effectValueI = 0, int quantityI = 1, int price = 10);
	
	
	// Getters
	std::string GetName() const;

	std::string GetDescription() const;
	
	std::string GetItemType() const;

	int GetEffect() const;

	int GetQuantity() const;

	int GetPrice() const;

	// Actions
	void AddQuantity(int amount);

	bool UseOne();

	void DisplayItem() const;
};