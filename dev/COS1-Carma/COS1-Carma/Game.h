#pragma once
#include <string>
#include "GrandHelper.h"
#include "Tribe.h"



class Game {
private:

	Tribe playerParty;
	bool isRunning;
	void DisplayMainMenu() const;
	void StartEncounter();
	void CreatePlayerCreation();
	Tribe CreateEnemyWave(); // added notes Randomized waves
	int SelectEnemyTarget(Tribe& enemyTribe); // added notes Selection of targets
	int currentTier = 1; // Tracks current tier to progress game
	void OpenMerchantShop(); // Merchant Shop
	void SaveGame(); // Saving Profiles
	void LoadGame(); // Loading Saves


public:

	Game();

	void Run();
};