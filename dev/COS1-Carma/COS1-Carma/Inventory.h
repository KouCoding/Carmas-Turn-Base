#pragma once
#include "GrandHelper.h"
#include <string.h>
#include <vector>


// Inventoru for classes
class Inventory {
private:

	std::string name;
	std::string description;
	int effectValue;
	int quantity;

public:

	Inventory(std::string nameI = "No Item", std::string descriptionI = "No Description", int effectValueI = 0, int quantityI = 0);

	std::string GetName() const;

	std::string GetDescription() const;

	int GetEffect() const;

	int GetQuantity() const;

	void AddQuantity(int amount);

	bool UseOne();

	void DisplayItem() const;
};