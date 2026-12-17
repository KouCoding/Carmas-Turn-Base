#include "GrandHelper.h"
#include <string.h>
#include <vector>
#include "Inventory.h"


// Inventoru for classes

Inventory::Inventory(std::string nameI, std::string descriptionI, int effectValueI, int quantityI) : name(nameI), description(descriptionI), effectValue(effectValueI), quantity(quantityI)
{
	if (quantity < 0)
	{
		quantity = 0;
	}
}

std::string Inventory::GetName() const { return name; }

std::string Inventory::GetDescription() const { return description; }

int Inventory::GetEffect() const { return effectValue; }

int Inventory::GetQuantity() const { return quantity; }

void Inventory::AddQuantity(int amount) {

	quantity += amount;
}

bool Inventory::UseOne() {

	if (quantity > 0)
	{
		quantity -= 1;
		return true;
	}
	else
	{
		return false;
	}
}

void Inventory::DisplayItem() const {

	GrandHelper::WriteLine("Name: " + name);
	GrandHelper::WriteLine("Quantity: " + std::to_string(quantity));
	GrandHelper::WriteLine("Description: " + description);
}

