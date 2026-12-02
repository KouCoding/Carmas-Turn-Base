#include "GrandHelper.h"
#include <vector>
#include <string>
#include "Game.h"




Game::Game() : isRunning(true), playerParty("") {} // Changed to only initialize isRunning and playerParty.


void Game::CreatePlayerCreation() 
{
	std::string playerName = GrandHelper::UserInputString("Please enter your name. ", false);

	Gyun newPlayer;

	bool nationConfirmed = false;

	while (!nationConfirmed)
	{
		GrandHelper::ClearConsoleWindow();

		GrandHelper::WriteLine("       ___________________________________________________________________________________");
		GrandHelper::WriteLine("       |		                      Nations                                    | ");
		GrandHelper::WriteLine("       |   1. Anssepu (Forest) 2. Emzadi (Desert) 3. JhalemasQu (Sky) 4. Bothima (Fire)  |\n", 22);
		GrandHelper::WriteLine("       |   Buff: +HP/Soul Res | Buff: +Def/Crystal Gain | Buff: +Atk | Buff: Evd         |\n", 22);
		GrandHelper::WriteLine("       |   Trait: Verdant | Trait: Sandstone | Trait: Resonant | Trait: Cinder           |");
		GrandHelper::WriteLine("       |                                                                                 | ");
		GrandHelper::WriteLine("       -----------------------------------------------------------------------------------");

		Gyun nationA("Anssepu", "Verdant", "", "", 110, 110, 14, 10, 45, 45);
		Gyun nationE("Emzadi", "Sandstone", "", "", 85, 85, 16, 12, 25, 25);
		Gyun nationJ("JhalemasQu", "Resonant", "", "", 95, 95, 20, 6, 30, 30);
		Gyun nationB("Bothima", "Cinder", "", "", 100, 100, 19, 8, 35, 35);
		


		int choice = GrandHelper::UserInputInteger("Pick a Nation between (1-4) ", 1, 4);

		switch (choice)
		{
		case 1:

			GrandHelper::WriteLine("Starting Stats:");

			nationA.DisplayStats();

			GrandHelper::WriteLine("Description:");
			GrandHelper::WriteLine("Starter Trait: Verdant Communion | Healing skills and restorative favors"
					" gain a +25% bonus potency.\nBuff: | Higher starting Max Health and Soul resistance.\n"
					"Debuff: | Lower base Physical Attack (relies on outlasting foes and using nature magic).");

			newPlayer = nationA;
			newPlayer.SetName(playerName);
			
			break;

		case 2:
			
			GrandHelper::WriteLine("Starting Stats:");

			nationE.DisplayStats();

			GrandHelper::WriteLine("Description:");
			GrandHelper::WriteLine("Starter Trait: Sandstone Apothecary | Starts with +2 extra Potion Capacity"
					" (and higher sucess/yield when brewing potions in camps).\nBuff: | Higher Defense and"
					" bonus Crystal drops after battles.\nDebuff: | Lower base Max Health (built around"
					" resource and item management.");

			newPlayer = nationE;
			newPlayer.SetName(playerName);
		
			break;

		case 3:

			GrandHelper::WriteLine("Starting Stats:");

			nationJ.DisplayStats();

			GrandHelper::WriteLine("Description:");
			GrandHelper::WriteLine("Starter Trait: Resonant Echo | 45% chance to disorient/skip an enemy turn.\n"
					"Buff: | Higher Attack rolls ( rolling 90%-130% damage instead of 80%-120%.\nDebuff: |"
					" Lower base Defense (fragile psychic strikers).");

			newPlayer = nationJ;
			newPlayer.SetName(playerName);
		
			break;

		case 4:

			GrandHelper::WriteLine("Starting Stats:");

			nationB.DisplayStats();

			GrandHelper::WriteLine("Description:");
			GrandHelper::WriteLine("Starter Trait: Cinder Veil | Every attack shrouds the fighter in smoke granting"
					" a 20% chance to lower enemy accuracy with an attack.\nBuff: | Higher Soul Capacity.\n"
					"Debuff: | Self-burn / Soul strain (using heavy fire/smoke skills cost a small amount"
					" of HP or Soul).");

			newPlayer = nationB;
			newPlayer.SetName(playerName);
			
			break;

		default:
			break;
		}

		int confirmChoice = GrandHelper::UserInputInteger("1. Confirm Nation. 2. Choose Another Nation. ", 1, 2);

		if (confirmChoice == 1)
		{
			nationConfirmed = true;
			GrandHelper::Write("Nation Chosen... ");
			GrandHelper::WriteLine(newPlayer.GetNation());
			playerParty.AddMember(newPlayer);
			GrandHelper::UserInputString("Please press enter to continue...", true);
			GrandHelper::ClearConsoleWindow();
		}
		if (confirmChoice == 2)
		{

		}
	
	}
}

void Game::StartEncounter() 
{

	Tribe enemyTribe("Wild Beast");

	Gyun enemy1("Xiolem", "", "", "Xiolem Scout", 45, 45, 13, 2, 15);

	enemyTribe.AddMember(enemy1);

	Gyun& playerRef = playerParty.GetMember(0);

	Gyun& enemyRef = enemyTribe.GetMember(0);

	int finalDamage = 0;
	int rDamagePercent = 0;
	int rDamage = 0;
	int turnCount = 0;
	
	while (!playerParty.isDefeated() && !enemyTribe.isDefeated())
	{
		
		GrandHelper::ClearConsoleWindow();

		GrandHelper::WriteLine("Encounter!");

		playerRef.DisplayStats();
		GrandHelper::WriteLine();
		enemyRef.DisplayStats();

		GrandHelper::WriteLine("\n\n");
		GrandHelper::WriteLine("Turn " + std::to_string(turnCount));
		int choice = GrandHelper::UserInputInteger("1. Attack 2. Anseepu Heal Favor. ", 1, 2);

		switch (choice)
		{
		case 1:


			turnCount++;
			GrandHelper::WriteLine("Turn " + std::to_string(turnCount));

		
			GrandHelper::WriteLine(playerRef.GetName() + " attacked.");
			rDamagePercent = GrandHelper::RandomNumberGenerator(80, 120);
			rDamage = (playerRef.GetAttack() * rDamagePercent) / 100;
			finalDamage = enemyRef.TakeDamage(rDamage);

			GrandHelper::Write("Enemy took ");
			GrandHelper::Write(finalDamage);
			GrandHelper::WriteLine(" damage.");
			
			break;
		case 2:
			turnCount++;
			GrandHelper::WriteLine("Turn " + std::to_string(turnCount));

			GrandHelper::WriteLine(playerRef.GetName() + "healed for 15HP");
			playerRef.Heal(15);
			
			break;
		default:

			GrandHelper::WriteLine("Please choose the follow battle options.");
			break;
		}


		if (enemyRef.IsAlive())
		{

			turnCount++;
			GrandHelper::WriteLine("Turn " + std::to_string(turnCount));


			GrandHelper::WriteLine(enemyRef.GetName() + " has attacked. ");
			rDamagePercent = GrandHelper::RandomNumberGenerator(80, 120);
			rDamage = (enemyRef.GetAttack() * rDamagePercent) / 100;

			finalDamage = playerRef.TakeDamage(rDamage);


			GrandHelper::Write(playerRef.GetName() + " took ");
			GrandHelper::Write(finalDamage);
			GrandHelper::WriteLine(" damage.");

		}

		GrandHelper::UserInputString("Press enter to continue. ", true);
	
	}

	if (enemyTribe.isDefeated())
	{
		GrandHelper::ClearConsoleWindow();
		GrandHelper::WriteLine("Encounter Won!\n");
		
		int reward = enemyRef.GenerateCrystalDrops();

		GrandHelper::WriteLine("Crystals earned from battle: " + std::to_string(reward));

		if (playerRef.GetNation() == "Emzadi")
		{
			
			reward = (reward * 150) / 100;
			GrandHelper::WriteLine("Emzadi Bonus: 50% ");
			GrandHelper::WriteLine("Crystals Earned: " + std::to_string(reward));
			playerRef.AddCrystals(reward);
		}
		else
		{
			playerRef.AddCrystals(reward);
		}
	}
	else
	{
		GrandHelper::ClearConsoleWindow();
		GrandHelper::WriteLine("Encounter Lost");

		playerRef.Heal(999);
		GrandHelper::Write(playerRef.GetName());
		GrandHelper::WriteLine(" was returned back to camp...");
	}



}

void Game::DisplayMainMenu() const 
{
	GrandHelper::WriteLine("1. Start Encounter. 2. Display Party. 3. Create Character 4. Exit Game");
}


void Game::Run()
{
	while (isRunning != false)
	{
		Game::DisplayMainMenu();

		int choice = GrandHelper::UserInputInteger("Choose the following options. ", 1, 4);

		switch (choice)
		{
		case 1:

			if (playerParty.GetMemberCount() == 0)
			{
				GrandHelper::WriteLine("Please create a character before beginning your adventure.");

			}
			else
			{
				Game::StartEncounter();
			}
			break;

		case 2:

			if (playerParty.GetMemberCount() == 0)
			{
				GrandHelper::WriteLine("Please create a character before beginning your adventure.");
			}
			else
			{
				playerParty.DisplayParty();
			}
			break;

		case 3:

			Game::CreatePlayerCreation();

			break;

		case 4:

			GrandHelper::WriteLine("The battle continues another time...");
			isRunning = false;
			break;
		default:

			GrandHelper::WriteLine("Invalid choice option. Please Try again. ");
			break;
		}
	}
}

