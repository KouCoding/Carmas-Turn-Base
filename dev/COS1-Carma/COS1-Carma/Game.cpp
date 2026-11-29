#include "GrandHelper.h"
#include <vector>
#include <string>
#include "Game.h"




Game::Game() : isRunning(true), playerParty("Soleema", 0) {} // Changed to only initialize isRunning and playerParty.


void Game::CreatePlayerCreation() 
{
	std::string playerName = GrandHelper::UserInputString("Please enter your name.", false);

	GrandHelper::Write("Anssepu\n______________");
}

void Game::StartEncounter() 
{

	Tribe enemyTribe("Wild Beast");

	Gyun enemy1("Xiolem", "", "Xiolem Scout", 60, 60, 10, 5, 15);

	enemyTribe.AddMember(enemy1);

	Gyun& cacileRef = playerParty.GetMember(0);

	Gyun& enemyRef = enemyTribe.GetMember(0);

	int finalDamage = 0;
	int rDamagePercent = 0;
	int rDamage = 0;
	int turnCount = 0;
	
	while (!playerParty.isDefeated() && !enemyTribe.isDefeated())
	{
		
		GrandHelper::ClearConsoleWindow();

		GrandHelper::WriteLine("Encounter!");

		cacileRef.DisplayStats();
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

		
			GrandHelper::WriteLine("Cäcile attacked.");
			rDamagePercent = GrandHelper::RandomNumberGenerator(80, 120);
			rDamage = (cacileRef.GetAttack() * rDamagePercent) / 100;
			finalDamage = enemyRef.TakeDamage(rDamage);

			GrandHelper::Write("Enemy took ");
			GrandHelper::Write(finalDamage);
			GrandHelper::WriteLine(" damage.");
			
			break;
		case 2:
			turnCount++;
			GrandHelper::WriteLine("Turn " + std::to_string(turnCount));

			GrandHelper::WriteLine("Cäcile healed for 15HP");
			cacileRef.Heal(15);
			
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

			finalDamage = cacileRef.TakeDamage(rDamage);


			GrandHelper::Write("Cäcile took ");
			GrandHelper::Write(finalDamage);
			GrandHelper::WriteLine(" damage.");

		}

		GrandHelper::UserInputString("Press enter to continue. ", true);
	

		
	}

	if (enemyTribe.isDefeated())
	{
		GrandHelper::ClearConsoleWindow();
		GrandHelper::WriteLine("Encounter Won!\n");

		GrandHelper::WriteLine("Crystals earned from battle 15.");
		
		playerParty.AddCrystals(15);
	}
	else
	{
		GrandHelper::ClearConsoleWindow();
		GrandHelper::WriteLine("Encounter Lost");

		cacileRef.Heal(999);
		GrandHelper::WriteLine("Cäcile was returned back to camp...");
	}



}

void Game::DisplayMainMenu() const 
{
	GrandHelper::WriteLine("1. Start Encounter. 2. Display Party. 3. Exit Game");
}


void Game::Run()
{
	while (isRunning != false)
	{
		Game::DisplayMainMenu();

		int choice = GrandHelper::UserInputInteger("Choose the following options. ", 1, 3);

		switch (choice)
		{
		case 1:

			Game::StartEncounter();
			break;

		case 2:

			playerParty.DisplayParty();
			break;

		case 3:

			GrandHelper::WriteLine("The battle continues another time...");
			isRunning = false;
			break;
		default:

			GrandHelper::WriteLine("Invalid choice option. Please Try again. ");
			break;
		}
	}
}

