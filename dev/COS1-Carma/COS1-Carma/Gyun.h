// This header file is for the creation of the Gyun ( which are humans in the Grand Ile world )
// And declare any methods that are going to be used in its creation.
#pragma once
#include <string>
#include "Inventory.h"

class Gyun {
private:

	std::string nation; // new added | notes
	std::string trait; // new added | notes
	std::string tribe;
	std::string name;
	int health;
	int maxHealth;
	int attack;
	int defense;
	int soul;
	int maxSoul;
	int crystals;
	int enemyTier;
	std::vector<Inventory> inventory;
	

public:

	// Constructor W/ Default values
	Gyun(std::string playerNation = "no nation", std::string playerTrait = "no trait", std::string playerTribe = "no tribe", std::string playerName = "Sam",
		int playerHealth = 100, int playerMaxHealth = 100, int attackP = 15, int defenseP = 5, 
		int playerSoul = 20, int playerMaxSoul = 20, int playerCrystals = 0, int enemyTier = 1, std::vector<Inventory> playerinventory = {});
	// added player trait to constructor | notes
	
	// Getters

	std::string GetNation() const; // Getter for nation | notes

	std::string GetTrait() const; // Getter for trait | notes

	std::string GetTribe() const;
	
	std::string GetName() const;

	int GetCrystals() const;

	int GetHealth() const;

	int GetMaxHealth() const;

	int GetAttack() const;

	int GetDefense() const;

	int GetSoul() const;

	int GetMaxSoul() const; // added | notes

	bool IsAlive() const;


	// Action Member Variables

	int TakeDamage(int damage);

	int TakeTrueDamage(int damage); // added | notes

	int Heal(int amount);

	void DisplayStats() const;

	void AddCrystals(int amount);

	int GenerateCrystalDrops() const;

	bool SpendSoul(int cost); // added | notes

	void RestoreSoul(int amount); // added | notes

	void AddItem(const Inventory& newItem);

	bool UseNamedItem(std::string itemName);

	void DisplayInventory() const;

	int GetInventoryCount() const; // added notes

	Inventory& GetInventoryItem(int index); // added notes

	int SpendCrystals(int cost); // added notes

	// Setters

	void SetName(std::string newName);

	void SetDefense(int newDefense); // added | notes

};