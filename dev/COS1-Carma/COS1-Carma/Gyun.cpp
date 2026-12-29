// This is where we will define all methods for the creation of the Gyuns ( humans )
#include "Gyun.h"
#include "GrandHelper.h"
#include "Tribe.h"


// Constructor W/ initialization list
Gyun::Gyun(std::string playerNation, std::string playerTrait, std::string playerTribe, std::string playerName, int playerHealth, 
	int playerMaxHealth, int attackP, int defenseP, int playerSoul, int playerMaxSoul, int playerCrystals, int enemyTier, std::vector<Inventory> playerinventory)
	: nation(playerNation), trait(playerTrait), tribe(playerTribe), name(playerName), health(playerHealth), maxHealth(playerMaxHealth), 
	attack(attackP), defense(defenseP), soul(playerSoul), maxSoul(playerMaxSoul), crystals(playerCrystals), enemyTier(enemyTier), inventory(playerinventory)
{
	// Safety check for overhealth.
	if (health > maxHealth)
	{
		health = maxHealth;
	}

	if (soul > maxSoul)
	{
		soul = maxSoul;
	}
}


std::string Gyun::GetNation() const { return nation; }

std::string Gyun::GetTrait() const { return trait; } // added | notes

std::string Gyun::GetTribe() const { return tribe; }

std::string Gyun::GetName() const { return name; }

int Gyun::GetCrystals() const { return crystals; } // added | notes

int Gyun::GetHealth() const { return health; }

int Gyun::GetMaxHealth() const { return maxHealth; }

int Gyun::GetAttack() const { return attack; }

int Gyun::GetDefense() const { return defense; }

int Gyun::GetSoul() const { return soul; }

int Gyun::GetMaxSoul() const { return maxSoul; }

bool Gyun::IsAlive() const { return health > 0; }

int Gyun::TakeDamage(int damage) 
{
	// new variable to store results from damage - defense.
	int actualDamage = damage - defense;

	// if the actual damage is clamped to 0 it stops defense from heal targets.
	// also stops negative damage from happening.
	if (actualDamage < 0)
	{
		actualDamage = 0;
	}

	health = health - actualDamage;

	// Guard check so health doesn't go below 0
	if (health < 0)
	{
		health = 0;
	}

	return actualDamage;
}

int Gyun::TakeTrueDamage(int damage) 
{		

	if (damage < 0)
	{
		damage = 0;
	}
	
	health -= damage;

	if (health < 0)
	{
		health = 0;
	}

	return damage;
}

int Gyun::Heal(int amount) 
{
	if (nation == "Anssepu")
	{
		amount = (amount * 125) / 100;
	}

	health += amount;

	// Heal Check to make sure overheal doesn't make health go past its max.
	if (health > maxHealth)
	{
		health = maxHealth;
	}

	return amount;
}

void Gyun::DisplayStats() const
{
	GrandHelper::WriteLine("Name: " + name);
	GrandHelper::WriteLine("Nation: " + nation);
	GrandHelper::WriteLine("Trait: " + trait);
	// Converted to string using std::to_string
	GrandHelper::WriteLine("Crystals: " + std::to_string(crystals));
	GrandHelper::WriteLine("Health: " + std::to_string(health));
	GrandHelper::WriteLine("Attack: " + std::to_string(attack));
	GrandHelper::WriteLine("Defense: " + std::to_string(defense));
	GrandHelper::WriteLine("Soul: " + std::to_string(soul));
	
}

void Gyun::SetName(std::string newName)  // added | notes
{ name = newName; }

void Gyun::SetDefense(int newDefense)
{
	defense = newDefense; 
	
	if (defense < 0)
	{
		defense = 0;
	}
}

void Gyun::AddCrystals(int amount) 
{ crystals += amount; }

int Gyun::GenerateCrystalDrops() const // added | notes
{
	
	switch (enemyTier)
	{
	case 1: // Beginner Tier

		
			return GrandHelper::RandomNumberGenerator(5, 10);
		
		break;

	case 2: // Intermediate Tier

		
			return GrandHelper::RandomNumberGenerator(10, 30);
		
		break;

	case 3: // Hard Tier

		
			return GrandHelper::RandomNumberGenerator(30, 60);
		
		break;

	case 4: // Boss Tier

	
			return GrandHelper::RandomNumberGenerator(100, 150);
		
		break;

	default:

		return 5; // fallback in case enemy tier reads a wrong number
		break;
	}
}

bool Gyun::SpendSoul(int cost) 
{ 

	if (soul >= cost)
	{
		soul -= cost;
		return true;
	}
	else
	{
		GrandHelper::WriteLine("Not enough soul.");
		return false;
	}
}

void Gyun::RestoreSoul(int amount) 
{
	soul += amount;

	if (soul >= maxSoul)
	{
		soul = maxSoul;
	}
}

void Gyun::AddItem(const Inventory& newItem) {

	for (Inventory& item : inventory) {
		
		if (item.GetName() == newItem.GetName())
		{
			item.AddQuantity(newItem.GetQuantity());
			return;

		}
	
	}

	inventory.push_back(newItem);
}

bool Gyun::UseNamedItem(std::string itemName) { // Using Item
	
	for (Inventory& item : inventory) {
		
		if (item.GetName() == itemName)
		{
			if (item.UseOne())
			{
				Heal(item.GetEffect());
				return true;
			}
			
		}

	}

	return false;

}

void Gyun::DisplayInventory() const { // Show inventory
	
	if (inventory.empty())
	{
		GrandHelper::WriteLine("Inventory is empty");
	}
	else
	{
		for (const Inventory& item : inventory) {
			
			item.DisplayItem();
		}
	}
}

Inventory& Gyun::GetInventoryItem(int index) {

	return inventory.at(index);
}

int Gyun::GetInventoryCount() const {

	return static_cast<int>(inventory.size());
}

int Gyun::SpendCrystals(int cost) {

	if (crystals >= cost)
	{
		crystals -= cost;
		return true;
	}
	else
	{
		GrandHelper::UserInputString("Not enough Crystals!", true);
		return false;
	}
	
}