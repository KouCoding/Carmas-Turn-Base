#include "GrandHelper.h"
#include <vector>
#include <string>
#include "Game.h"




Game::Game() : isRunning(true), playerParty("") {} // Changed to only initialize isRunning and playerParty.

Tribe Game::CreateEnemyWave() 
{
	Tribe wave("Enemy Wave");
	int roll = GrandHelper::RandomNumberGenerator(1, 3);
	
	
	switch (roll)
	{
	case 1:
		// Tier 1
	{
		Gyun enemy1("", "", "Xiolem", "Xiolem Scout", 45, 45, 16, 4, 0, 0, 0, 1);
		Gyun enemy2("", "", "Xiolem", "Xiolem Tracker", 55, 55, 17, 5, 0, 0, 0, 1);
		Gyun enemy3("", "", "Hollow", "Hollowed Villager", 35, 35, 15, 3, 0, 0, 0, 1);

		wave.AddMember(enemy1);
		wave.AddMember(enemy2);
		wave.AddMember(enemy3);

		break;
	}
	case 2:
	{
		Gyun enemy4("", "", "Hollow", "Pale Stalker", 75, 75, 23, 8, 0, 0, 0, 2);
		Gyun enemy5("", "", "Hollow", "Crag Maw Beast", 70, 70, 24, 7, 0, 0, 0, 2);

		wave.AddMember(enemy4);
		wave.AddMember(enemy5);

		break;
	}
	default:
		break;
	}
}

int Game::SelectEnemyTarget(Tribe& enemyTribe) 
{
	if (enemyTribe.GetMemberCount() == 1)
	{
		return 0;
	}
	else
	{
		for (int i = 0; i < enemyTribe.GetMemberCount(); i++)
		{
			Gyun& current = enemyTribe.GetMember(i);

			GrandHelper::WriteLine(i + 1);

			GrandHelper::WriteLine(current.GetName());
		

			if (current.IsAlive())
			{
				GrandHelper::WriteLine("HP: " + std::to_string(current.GetHealth()));
			}
			else
			{
				GrandHelper::WriteLine("[DEFEATED]");
			}

		
		}

		while (true)
		{
			int choice = GrandHelper::UserInputInteger("Select Enemy", 1, enemyTribe.GetMemberCount());

			int index = choice - 1;

			if (enemyTribe.GetMember(index).IsAlive())
			{
				return index;
			}
			else
			{
				GrandHelper::WriteLine("Enemy is already dead");
			}


		}
	}
	
}

void Game::CreatePlayerCreation() 
{
	std::string playerName = GrandHelper::UserInputString("Please enter your name. ", false);

	std::vector<Inventory> playerI = {};
	Gyun newPlayer;

	bool nationConfirmed = false;

	while (!nationConfirmed)
	{
		GrandHelper::ClearConsoleWindow();

		GrandHelper::WriteLine("       ______________________________________________________________________________________");
		GrandHelper::WriteLine("       |		                      Nations                                       |");
		GrandHelper::WriteLine("       |   1. Anssepu (Forest)| 2. Emzadi (Desert) 3. JhalemasQu (Sky) 4. Bothimia (Fire)   |\n", 22);
		GrandHelper::WriteLine("       |                                                                                    |");
		GrandHelper::WriteLine("       |   Buff: +HP/Soul Res | Buff: +Def/Crystal Gain | Buff: +Atk | Buff: Evd            |\n", 22);
		GrandHelper::WriteLine("       |   Debuff: -PhysAtk | Debuff: -HP | Debuff: -Def | Debuff: -HP/Self                 |\n", 22);
		GrandHelper::WriteLine("       |                                                                                    |");
		GrandHelper::WriteLine("       |   Trait: Verdant | Trait: Sandstone | Trait: Resonant | Trait: Cinder              |");
		GrandHelper::WriteLine("       |                                                                                    |");
		GrandHelper::WriteLine("       --------------------------------------------------------------------------------------");

		
		Gyun nationA("Anssepu", "Verdant", "", playerName, 110, 110, 14, 10, 45, 45, 0, 1, playerI);
		Gyun nationE("Emzadi", "Sandstone", "", playerName, 85, 85, 16, 12, 25, 25, 0, 1, playerI);
		Gyun nationJ("JhalemasQu", "Resonant", "", playerName, 95, 95, 20, 6, 30, 30, 0, 1, playerI);
		Gyun nationB("Bothimia", "Cinder", "", playerName, 100, 100, 19, 8, 35, 35, 0, 1, playerI);
		
		

		int choice = GrandHelper::UserInputInteger("Pick a Nation between (1-4) ", 1, 4);

		switch (choice)
		{
		case 1:

		
			nationA.DisplayStats();


			GrandHelper::WriteLine("Description:");
			GrandHelper::WriteLine("Starter Trait: Verdant Communion | Healing skills and restorative favors"
					" gain a +25% bonus potency.\nBuff: | Higher starting Max Health and Soul resistance.\n"
					"Debuff: | Lower base Physical Attack (relies on outlasting foes and using nature magic).");

			newPlayer = nationA;

			break;

		case 2:
			GrandHelper::ClearConsoleWindow();

			GrandHelper::WriteLine("                 / \\");
			GrandHelper::WriteLine("                /   \\");
			GrandHelper::WriteLine("               /     \\ ");
			GrandHelper::WriteLine("              /_______\\ ");
			GrandHelper::WriteLine("             /   / \\   \\");
			GrandHelper::WriteLine("            /___// \\\\___\\");
			GrandHelper::WriteLine("                / | \\       ");
			GrandHelper::WriteLine("            [==/==|==\\==]       ");
			GrandHelper::WriteLine("              /   |   \\       ");
			GrandHelper::WriteLine("           [=/====|====\\=]        ");
			GrandHelper::WriteLine("            / (   |   ) \\       ");
			GrandHelper::WriteLine("           / (    |    ) \\             ");
			GrandHelper::WriteLine("          /  |    |    |  \\       ");
			GrandHelper::WriteLine("         /___|____|____|___\\       ");

			GrandHelper::WriteLine();

			nationE.DisplayStats();

			GrandHelper::WriteLine("Description:");
			GrandHelper::WriteLine("Starter Trait: Sandstone Apothecary | Starts with +2 extra Potion Capacity"
					" (and higher success/yield when brewing potions in camps).\nBuff: | Higher Defense and"
					" bonus Crystal drops after battles.\nDebuff: | Lower base Max Health (built around"
					" resource and item management.");

			newPlayer = nationE;
			
			break;

		case 3:
			
			nationJ.DisplayStats();

			GrandHelper::WriteLine("Description:");
			GrandHelper::WriteLine("Starter Trait: Resonant Echo | 45% chance to disorient/skip an enemy turn.\n"
					"Buff: | Higher Attack rolls (rolling 90%-130% damage instead of 80%-120%.)\nDebuff: |"
					" Lower base Defense (fragile psychic strikers).");

			newPlayer = nationJ;
		
			break;

		case 4:
			

			nationB.DisplayStats();

			GrandHelper::WriteLine("Description:");
			GrandHelper::WriteLine("Starter Trait: Cinder Veil | Every attack shrouds the fighter in smoke granting"
					" a 20% chance to lower enemy accuracy with an attack.\nBuff: | Higher Soul Capacity.\n"
					"Debuff: | Self-burn / Soul strain (using heavy fire/smoke skills cost a small amount"
					" of HP or Soul).");

			newPlayer = nationB;
	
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
			if (newPlayer.GetNation() == "Emzadi")
			{
				Inventory healthPotion("Health Potion", "Regenerates 20HP.", 20, 2);
				newPlayer.AddItem(healthPotion);
			}
			else if (newPlayer.GetNation() == "JhalemasQu" || newPlayer.GetNation() == "Bothimia")
			{
				Inventory healthPotion("Health Potion", "Regenerates 20HP.", 20, 1);
				newPlayer.AddItem(healthPotion);
			}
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

	Tribe enemyTribe = CreateEnemyWave();

	Gyun& playerRef = playerParty.GetMember(0);

	enemyTribe.DisplayParty();

	int finalDamage = 0;
	int rDamagePercent = 0;
	int rDamage = 0;
	int turnCount = 0;
	
	bool enemyStunned = false; // Sky Tribe Stun
	
	bool smokeActivated = false; // Evasion Passive for Bothimia

	int debuffTimer = 0;

	int baseEnemyDefense; // need to fix for passive


	while (!playerParty.isDefeated() && !enemyTribe.isDefeated())
	{
		
		GrandHelper::ClearConsoleWindow();

		GrandHelper::WriteLine("Encounter!");

		playerRef.DisplayStats();
		GrandHelper::WriteLine();
		enemy.DisplayStats();

		GrandHelper::WriteLine("\n\n");
		GrandHelper::WriteLine("Turn " + std::to_string(turnCount));
		
		int choice = GrandHelper::UserInputInteger("1. Attack. 2. Health Potion. 3. Nation Skill. 4. Camp. ", 1, 4);

		int healAmount = GrandHelper::RandomNumberGenerator(1, 10);
		
		int roll = 0;

		switch (choice)
		{
		case 1:

			if (playerRef.GetNation() == "JhalemasQu")
			{
			
				GrandHelper::WriteLine("Nation Passive Activate.");

				roll = GrandHelper::RandomNumberGenerator(1, 100);

				if (roll <= 30)
				{
				
					turnCount++;
					GrandHelper::WriteLine("Turn " + std::to_string(turnCount));

					GrandHelper::WriteLine(playerRef.GetName() + " attacked.");
					rDamagePercent = GrandHelper::RandomNumberGenerator(90, 130);

					rDamage = (playerRef.GetAttack() * rDamagePercent) / 100;
					finalDamage = enemyRef.TakeDamage(rDamage);

					GrandHelper::Write("Enemy took ");
					GrandHelper::Write(finalDamage);
					GrandHelper::WriteLine(" damage.");

					enemyStunned = true;
				}
				else
				{
					turnCount++;
					GrandHelper::WriteLine("Turn " + std::to_string(turnCount));

					GrandHelper::WriteLine(playerRef.GetName() + " attacked.");
					rDamagePercent = GrandHelper::RandomNumberGenerator(90, 130);

					rDamage = (playerRef.GetAttack() * rDamagePercent) / 100;
					finalDamage = enemyRef.TakeDamage(rDamage);

					GrandHelper::Write("Enemy took ");
					GrandHelper::Write(finalDamage);
					GrandHelper::WriteLine(" damage.");
				}

			}
			else if (playerRef.GetNation() == "Bothimia")
			{
				GrandHelper::WriteLine("Nation Passive Activate.");

				turnCount++;
				GrandHelper::WriteLine("Turn " + std::to_string(turnCount));

				roll = GrandHelper::RandomNumberGenerator(1, 100);

				if (roll <= 20)
				{

		
						GrandHelper::WriteLine(playerRef.GetName() + " attacked.");
						rDamagePercent = GrandHelper::RandomNumberGenerator(80, 120);
						rDamage = (playerRef.GetAttack() * rDamagePercent) / 100;
						finalDamage = enemyRef.TakeDamage(rDamage);

						GrandHelper::Write("Enemy took ");
						GrandHelper::Write(finalDamage);
						GrandHelper::WriteLine(" damage.");

					
						smokeActivated = true;
					
				}
				else
				{
				
					GrandHelper::WriteLine(playerRef.GetName() + " attacked.");
					rDamagePercent = GrandHelper::RandomNumberGenerator(80, 120);
					rDamage = (playerRef.GetAttack() * rDamagePercent) / 100;
					finalDamage = enemyRef.TakeDamage(rDamage);

					GrandHelper::Write("Enemy took ");
					GrandHelper::Write(finalDamage);
					GrandHelper::WriteLine(" damage.");
				}

			}
			else
			{

				turnCount++;
				GrandHelper::WriteLine("Turn " + std::to_string(turnCount));


				GrandHelper::WriteLine(playerRef.GetName() + " attacked.");
				rDamagePercent = GrandHelper::RandomNumberGenerator(80, 120);
				rDamage = (playerRef.GetAttack() * rDamagePercent) / 100;
				finalDamage = enemyRef.TakeDamage(rDamage);

				GrandHelper::Write("Enemy took ");
				GrandHelper::Write(finalDamage);
				GrandHelper::WriteLine(" damage.");

			}
			break;
		case 2:
			
			if (playerRef.UseNamedItem("Health Potion"))
			{
				GrandHelper::WriteLine("Used Health Potion.");
				GrandHelper::Write("Healed for " + std::to_string(20));
				GrandHelper::WriteLine(" HP");
				GrandHelper::UserInputString("Press Enter To Continue", true);
				continue;
			}
			else
			{
				GrandHelper::WriteLine("No Health Potions Remaining.");
				GrandHelper::UserInputString("Press Enter To Continue", true);
				continue;
			}

			break;

		case 3:

			if (playerRef.GetNation() == "Anssepu")
			{
				if (playerRef.SpendSoul(10))
				{
					int heals = (30 * 125) / 100;
					GrandHelper::WriteLine("Anssepu's Renewal");
					GrandHelper::WriteLine("Healed for " + std::to_string(heals));
					playerRef.Heal(heals);
				}
				else
				{
					GrandHelper::WriteLine("No Soul");
					continue;
				}
			}
			else if (playerRef.GetNation() == "Emzadi")
			{
				if (playerRef.SpendSoul(10))
				{	
					rDamage = GrandHelper::RandomNumberGenerator();

					int flash = (rDamage * 90) / 100;
					GrandHelper::WriteLine("Alchemical Flash");
					GrandHelper::Write("Enemy took " + std::to_string(flash));
					enemyRef.TakeDamage(flash);
					GrandHelper::WriteLine(" damage.");

					GrandHelper::WriteLine("Enemy Defense Decreased");
					enemyRef.SetDefense(baseEnemyDefense - 2);
					debuffTimer = 2;
				}
				else
				{
					continue;
				}
			}
			else if (playerRef.GetNation() == "JhalemasQu")
			{
				if (playerRef.SpendSoul(10))
				{
					roll = GrandHelper::RandomNumberGenerator(90, 130);

					rDamage = roll;
					GrandHelper::WriteLine("Sonic Lance");
					GrandHelper::Write("Enemy took " + std::to_string(rDamage));
					enemyRef.TakeTrueDamage(rDamage);
					GrandHelper::WriteLine(" damage.");
				}
				else
				{
					continue;
				}
			}
			else if (playerRef.GetNation() == "Bothimia")
			{
				if (playerRef.SpendSoul(15))
				{
					for (int i = 0; i < enemyTribe.GetMemberCount(); i++) {
						
						if (enemyTribe.GetMember(i).IsAlive())
						{
							rDamage = GrandHelper::RandomNumberGenerator();

							finalDamage = (rDamage * 14) / 10;
							GrandHelper::WriteLine("Ashen Eruption");
							GrandHelper::Write("Enemy took " + std::to_string(finalDamage));
							
							enemyTribe.GetMember(i).TakeDamage(finalDamage);
							GrandHelper::WriteLine(" damage.");

							
						}
					}

					int selfD = GrandHelper::RandomNumberGenerator(1, 10);
					GrandHelper::WriteLine("Self Damage Taken " + std::to_string(selfD));
					playerRef.TakeTrueDamage(selfD);
				}
			}
			
			break;

		case 4:

			GrandHelper::WriteLine("Returning to camp");
			playerRef.Heal(999);
			playerRef.RestoreSoul(999);
			break;
		default:

			GrandHelper::WriteLine("Please choose the follow battle options.");
			break;
		}


		if (enemyStunned)
		{

			turnCount++;
			GrandHelper::WriteLine("Turn " + std::to_string(turnCount));

			GrandHelper::WriteLine("Passive Activated: 30 % Chance to stun.");
			GrandHelper::WriteLine("Enemy is disoriented by soundwaves.");

			enemyStunned = false;

		}
		else if (smokeActivated)
		{
			turnCount++;
			GrandHelper::WriteLine("Turn " + std::to_string(turnCount));

			GrandHelper::WriteLine("Passive Activated: 20% Chance to shroud yourselve in smoke.");
			GrandHelper::WriteLine("You were shrouded in smoke. Enemy attack missed.");

			smokeActivated = false;
		}
		else if (enemyRef.IsAlive())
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
		if (debuffTimer > 0)
		{
			debuffTimer--;

			if (debuffTimer == 0)
			{
				enemyRef.SetDefense(baseEnemyDefense);
			}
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
			GrandHelper::WriteLine("Emzadi Bonus: 50% Bonus Crystals");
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

