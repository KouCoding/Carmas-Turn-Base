#include "GrandHelper.h"
#include <string.h>
#include <vector>
#include "Inventory.h"


// Inventoru for classes

Inventory::Inventory(std::string nameI, std::string descriptionI, std::string itemType, int effectValueI, int quantityI, int price) : 
	name(nameI), description(descriptionI), itemType(itemType), effectValue(effectValueI), quantity(quantityI), price(price)
{
	if (quantity < 0)
	{
		quantity = 0;
	}
}

std::string Inventory::GetName() const { return name; }

std::string Inventory::GetDescription() const { return description; }

std::string Inventory::GetItemType() const { return itemType; }

int Inventory::GetEffect() const { return effectValue; }

int Inventory::GetQuantity() const { return quantity; }

int Inventory::GetPrice() const { return price; };

void Inventory::AddQuantity(int amount) {

	if (amount > 0)
	{
		quantity += amount;
	}
}

bool Inventory::UseOne() {

	if (quantity > 0)
	{
		quantity--;
		return true;
	}
	return false;
	
}

void Inventory::DisplayItem() const {

	GrandHelper::WriteLine(name + " (x" + std::to_string(quantity) + ") - " + description);

}

