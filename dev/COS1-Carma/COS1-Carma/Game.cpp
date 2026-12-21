#include "GrandHelper.h"
#include <vector>
#include <string>
#include "Game.h"
#include "Emblem.h"



Game::Game() : isRunning(true), playerParty("") {} // Changed to only initialize isRunning and playerParty.

Tribe Game::CreateEnemyWave() 
{
	Tribe wave("Enemy Wave");

	
	switch (currentTier)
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
		// Tier 2
		Gyun enemy4("", "", "Hollow", "Pale Stalker", 75, 75, 23, 8, 0, 0, 0, 2);
		Gyun enemy5("", "", "Hollow", "Crag Maw Beast", 70, 70, 24, 7, 0, 0, 0, 2);

		wave.AddMember(enemy4);
		wave.AddMember(enemy5);

		break;
	}
	case 3:
	 {
		// Tier 3
		Gyun enemy6("", "", "Hollow", "Pale Shadow", 95, 95, 27, 9, 0, 0, 0, 3);
		Gyun enemy7("", "", "Xiolem", "Xiolem Assassin", 110, 110, 30, 11, 0, 0, 0, 3);
		
		wave.AddMember(enemy6);
		wave.AddMember(enemy7);

		break;

	 }
	default:

		currentTier = 1;
		break;
	}

	return wave;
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

			GrandHelper::Write(i + 1);

			GrandHelper::WriteLine(" " + current.GetName());
		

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
			int choice = GrandHelper::UserInputInteger("Select Enemy: ", 1, enemyTribe.GetMemberCount());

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

			// Anssepu
			GrandHelper::ClearConsoleWindow();

			Emblem::ShowAnssepu();

			GrandHelper::WriteLine();

			nationA.DisplayStats();

			GrandHelper::WriteLine("Description:");
			GrandHelper::WriteLine("Starter Trait: Verdant Communion | Healing skills and restorative favors"
					" gain a +25% bonus potency.\nBuff: | Higher starting Max Health and Soul resistance.\n"
					"Debuff: | Lower base Physical Attack (relies on outlasting foes and using nature magic).");

			newPlayer = nationA;

			break;

		case 2:

			// Emzadi
			GrandHelper::ClearConsoleWindow();

			Emblem::ShowEmzadi();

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
			
			// JhalemasQu
			GrandHelper::ClearConsoleWindow();

			Emblem::ShowJhalemasQu();

			GrandHelper::WriteLine();

			nationJ.DisplayStats();

			GrandHelper::WriteLine("Description:");
			GrandHelper::WriteLine("Starter Trait: Resonant Echo | 45% chance to disorient/skip an enemy turn.\n"
					"Buff: | Higher Attack rolls (rolling 90%-130% damage instead of 80%-120%.)\nDebuff: |"
					" Lower base Defense (fragile psychic strikers).");

			newPlayer = nationJ;
		
			break;

		case 4:
			
			// Bothimia
			GrandHelper::ClearConsoleWindow();

			Emblem::ShowBothimia();

			GrandHelper::WriteLine();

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

		if (confirmChoice == 1) // Starting Inventory
		{
			nationConfirmed = true;
			GrandHelper::Write("Nation Chosen... ");
			GrandHelper::WriteLine(newPlayer.GetNation());
			if (newPlayer.GetNation() == "Emzadi")
			{
				Inventory healthPotion("Health Potion", "Regenerates 20HP.", "Heal", 20, 2, 10);
				newPlayer.AddItem(healthPotion);
			}
			else if (newPlayer.GetNation() == "JhalemasQu" || newPlayer.GetNation() == "Bothimia" || newPlayer.GetNation() == "Anssepu")
			{
				Inventory healthPotion("Health Potion", "Regenerates 20HP.", "Heal", 20, 1, 10);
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

	bool keepExploring = true;

	while (keepExploring)
	{
		Tribe enemyTribe = CreateEnemyWave();

		Gyun& playerRef = playerParty.GetMember(0);

		int finalDamage = 0;
		int rDamagePercent = 0;
		int rDamage = 0;
		int turnCount = 0;

		bool trapActivated = false; // blocks enemy from attack for set amount of turns

		int atkBoostAmount = 0; // bonus attack damage

		int atkBoostTimer = 0; // timer for boost

		bool enemyStunned = false; // Sky Tribe Stun

		bool smokeActivated = false; // Evasion Passive for Bothimia

		int debuffTimer = 0;

		int debuffEnemyIdx = -1;

		int baseEnemyDefense = 0; // need to fix for passive

		int totalReward = 0;

		bool keepExploring = true;

		int choice = 0;

		while (!playerParty.isDefeated() && !enemyTribe.isDefeated())
		{

			// Battle Stage
			GrandHelper::ClearConsoleWindow();

			GrandHelper::WriteLine();
			// HUD

			for (int i = 0; i < enemyTribe.GetMemberCount(); i++)
			{
				Gyun& enemy = enemyTribe.GetMember(i);
				GrandHelper::Write("[" + std::to_string(i + 1) + "] " + enemy.GetName(), 26);


			}
			GrandHelper::WriteLine();

			for (int i = 0; i < enemyTribe.GetMemberCount(); i++)
			{
				Gyun& enemy = enemyTribe.GetMember(i);

				if (enemy.IsAlive())
				{

					GrandHelper::Write("HP: " + std::to_string(enemy.GetHealth()), 26);
				}
				else
				{
					GrandHelper::Write("[DEFEATED]", 26);

				}

			}

			GrandHelper::WriteLine();

			for (int i = 0; i < enemyTribe.GetMemberCount(); i++)
			{
				Gyun& enemy = enemyTribe.GetMember(i);
				GrandHelper::Write("ATK: " + std::to_string(enemy.GetAttack()) + " DEF: " + std::to_string(enemy.GetDefense()), 26);

			}

			GrandHelper::WriteLine();

			GrandHelper::WriteLine("(==============================================================================) ");

			GrandHelper::Write("Turn " + std::to_string(turnCount));
			GrandHelper::WriteLine(" | Tier " + std::to_string(currentTier));

			// Player HUD
			// Line 1
			GrandHelper::Write("Name: " + playerRef.GetName() + " (" + playerRef.GetNation() + ")", 36);
			GrandHelper::WriteLine("| 1. Attack");
			// Line 2
			GrandHelper::Write("Trait: " + playerRef.GetTrait(), 36);
			GrandHelper::WriteLine("| 2. Open Inventory");
			// Line 3
			GrandHelper::Write("HP: " + std::to_string(playerRef.GetHealth()) + " Soul: " + std::to_string(playerRef.GetSoul()), 36);
			GrandHelper::WriteLine("| 3. Nation Skill");
			// Line 4
			if (atkBoostTimer > 0)
			{
				GrandHelper::Write("ATK: " + std::to_string(playerRef.GetAttack()) + "(" + std::to_string(atkBoostAmount) + ")" + " DEF: " + std::to_string(playerRef.GetDefense()), 36);
			}
			GrandHelper::Write("ATK: " + std::to_string(playerRef.GetAttack()) + " DEF: " + std::to_string(playerRef.GetDefense()), 36);
			GrandHelper::WriteLine("| 4. Flee");
			// Line 5
			GrandHelper::Write("Crystals: " + std::to_string(playerRef.GetCrystals()), 36);
			GrandHelper::WriteLine();

			GrandHelper::WriteLine("(==============================================================================) ");

			int choice = GrandHelper::UserInputInteger("Choice? ", 1, 4);

			int healAmount = GrandHelper::RandomNumberGenerator(1, 10);

			int roll = 0;

			switch (choice)
			{
			case 1: // Basic Attack

			{
				int targetIdx = SelectEnemyTarget(enemyTribe);

				Gyun& targetRef = enemyTribe.GetMember(targetIdx);
				// Passive Activation For Certain Nations
				if (playerRef.GetNation() == "JhalemasQu")
				{

					// Attack Scales to 90 - 130 due to Passive and 30% chance to stun
					GrandHelper::WriteLine("Nation Passive Active (Stun chance 30%+).");

					roll = GrandHelper::RandomNumberGenerator(1, 100);

					if (roll <= 30)
					{
						// Enemy Stunned
						turnCount++;
						GrandHelper::WriteLine("Turn " + std::to_string(turnCount));

						GrandHelper::WriteLine(playerRef.GetName() + " attacked.");
						rDamagePercent = GrandHelper::RandomNumberGenerator(90, 130);

						rDamage = ((playerRef.GetAttack() + atkBoostAmount ) * rDamagePercent) / 100;
						finalDamage = targetRef.TakeDamage(rDamage);

						GrandHelper::Write(targetRef.GetName() + " took " + std::to_string(finalDamage) + " damage.\n");

						enemyStunned = true;

						GrandHelper::WriteLine(targetRef.GetName() + " was stunned.");
						GrandHelper::UserInputString("Press Enter to continue.", true);

						continue;

					}
					else
					{
						turnCount++;
						GrandHelper::WriteLine("Turn " + std::to_string(turnCount));

						GrandHelper::WriteLine(playerRef.GetName() + " attacked.");
						rDamagePercent = GrandHelper::RandomNumberGenerator(90, 130);

						rDamage = ((playerRef.GetAttack() + atkBoostAmount) * rDamagePercent) / 100;
						finalDamage = targetRef.TakeDamage(rDamage);

						GrandHelper::Write(targetRef.GetName() + " took " + std::to_string(finalDamage) + " damage.\n");
					}

				}
				else if (playerRef.GetNation() == "Bothimia")
				{

					// Attacking gives 20% chance to shroud player in smoke
					GrandHelper::WriteLine("Nation Passive Active. (Edv: 20%+)");

					turnCount++;
					GrandHelper::WriteLine("Turn " + std::to_string(turnCount));

					roll = GrandHelper::RandomNumberGenerator(1, 100);

					if (roll <= 20)
					{

						// Smoke Activated
						GrandHelper::WriteLine(playerRef.GetName() + " attacked.");
						rDamagePercent = GrandHelper::RandomNumberGenerator(80, 120);
						rDamage = ((playerRef.GetAttack() + atkBoostAmount) * rDamagePercent) / 100;
						finalDamage = targetRef.TakeDamage(rDamage);

						GrandHelper::Write(targetRef.GetName() + " took " + std::to_string(finalDamage) + " damage.\n");

						smokeActivated = true;

					}
					else
					{

						GrandHelper::WriteLine(playerRef.GetName() + " attacked.");
						rDamagePercent = GrandHelper::RandomNumberGenerator(80, 120);
						rDamage = ((playerRef.GetAttack() + atkBoostAmount) * rDamagePercent) / 100;
						finalDamage = targetRef.TakeDamage(rDamage);

						GrandHelper::Write(targetRef.GetName() + " took " + std::to_string(finalDamage) + " damage.\n");

					}

				}
				else
				{

					turnCount++;
					GrandHelper::WriteLine("Turn " + std::to_string(turnCount));


					GrandHelper::WriteLine(playerRef.GetName() + " attacked.");
					rDamagePercent = GrandHelper::RandomNumberGenerator(80, 120);
					rDamage = ((playerRef.GetAttack() + atkBoostAmount) * rDamagePercent) / 100;
					finalDamage = targetRef.TakeDamage(rDamage);

					GrandHelper::Write(targetRef.GetName() + " took " + std::to_string(finalDamage) + " damage.\n");

				}
				break;

			}
			case 2: // Option 2: Open Inventory

				// Opens player inventory to use items.
			{

				if (playerRef.GetInventoryCount() == 0)
				{
					GrandHelper::UserInputString("Your bag is empty! "), true;
					continue;
				}
				else
				{
					GrandHelper::WriteLine("0. Cancel / Back.");

					for (int i = 0; i < playerRef.GetInventoryCount(); i++)
					{
						Inventory& item = playerRef.GetInventoryItem(i);

						GrandHelper::Write(i + 1);
						GrandHelper::WriteLine(item.GetName() + "(x" + std::to_string(item.GetQuantity()) + ") " + item.GetDescription());
					}

					choice = GrandHelper::UserInputInteger("Choose item (0 to cancel): ", 0, playerRef.GetInventoryCount());

					if (choice == 0)
					{
						continue;
					}
					else
					{
						Inventory& chosenItem = playerRef.GetInventoryItem(choice - 1);

						if (!chosenItem.UseOne())
						{
							GrandHelper::UserInputString("None Remaining!", true);
							continue;
						}
						else
						{
							turnCount++;
							
							if (chosenItem.GetItemType() == "Heal")
							{
								
								playerRef.Heal(chosenItem.GetEffect());

								GrandHelper::WriteLine("Healed for " + std::to_string(chosenItem.GetEffect()));
							}
							else if (playerRef.GetNation() == "Anssepu")
							{
								int heals = (30 * 125) / 100;

								healAmount = heals + chosenItem.GetEffect();

								GrandHelper::WriteLine("Anssepu's Bonus: Healed for " + std::to_string(healAmount));
							}
							if (chosenItem.GetItemType() == "Bomb")
							{
								for (int i = 0; i < enemyTribe.GetMemberCount(); i++)
								{
									enemyTribe.GetMember(i).TakeDamage(chosenItem.GetEffect());
									GrandHelper::WriteLine(enemyTribe.GetMember(i).GetName() + " took " + std::to_string(chosenItem.GetEffect()) + " damage.");
								}
							}
							if (chosenItem.Get)
							{

							}
						}
					}
				}


				break;

			}

			case 3: // Option 3: Nation Skills


				// Anssepu's Renewal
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
				{	// Alchemical Flash 
					{
						int targetIdx = SelectEnemyTarget(enemyTribe);

						Gyun& targetRef = enemyTribe.GetMember(targetIdx);

						if (playerRef.SpendSoul(10))
						{
							rDamage = GrandHelper::RandomNumberGenerator();

							int flash = (rDamage * 90) / 100;
							GrandHelper::WriteLine("Alchemical Flash");
							GrandHelper::Write(targetRef.GetName() + " took " + std::to_string(flash) + " damage.\n");
							targetRef.TakeDamage(flash);

							debuffEnemyIdx = targetIdx;
							baseEnemyDefense = targetRef.GetDefense();

							GrandHelper::WriteLine(targetRef.GetName() + " Defense Decreased");
							targetRef.SetDefense(baseEnemyDefense - 2);
							debuffTimer = 2;
						}
						else
						{
							GrandHelper::UserInputString("Press Enter To Continue.", true);
							continue;
						}

					}
				}
				else if (playerRef.GetNation() == "JhalemasQu")
				{

					// Sonic Lance
					{
						int targetIdx = SelectEnemyTarget(enemyTribe);

						Gyun& targetRef = enemyTribe.GetMember(targetIdx);

						if (playerRef.SpendSoul(10))
						{
							roll = GrandHelper::RandomNumberGenerator(90, 130);

							rDamage = roll;
							GrandHelper::WriteLine("Sonic Lance");
							GrandHelper::Write(targetRef.GetName() + " took " + std::to_string(rDamage) + " damage.\n");
							targetRef.TakeTrueDamage(rDamage);

						}
						else
						{
							GrandHelper::UserInputString("Press Enter To Continue.", true);
							continue;
						}
					}

				}
				else if (playerRef.GetNation() == "Bothimia")
				{
					// Ashen Eruption
					if (playerRef.SpendSoul(15))
					{
						for (int i = 0; i < enemyTribe.GetMemberCount(); i++) {

							if (enemyTribe.GetMember(i).IsAlive())
							{

								rDamagePercent = GrandHelper::RandomNumberGenerator(95, 130);

								rDamage = ((playerRef.GetAttack() + atkBoostAmount) * rDamagePercent) / 100;

								finalDamage = (rDamage * 14) / 10;
								GrandHelper::WriteLine("Ashen Eruption");
								GrandHelper::Write(enemyTribe.GetMember(i).GetName() + " took " + std::to_string(finalDamage) + " damage.\n");

								enemyTribe.GetMember(i).TakeDamage(finalDamage);

							}




						}

						int selfD = GrandHelper::RandomNumberGenerator(1, 10);
						GrandHelper::WriteLine("Self Damage Taken " + std::to_string(selfD));
						playerRef.TakeTrueDamage(selfD);
					}
					else
					{

						GrandHelper::WriteLine("Press Enter To Continue.", true);
						continue;
					}
				}

				break;

			case 4:

				roll = GrandHelper::RandomNumberGenerator(1, 100);

				if (roll <= 50)
				{
					GrandHelper::ClearConsoleWindow();
					GrandHelper::WriteLine("Escaped");
					keepExploring = false;
					return;
				}
				else
				{
					GrandHelper::WriteLine("The enemy blocks you from escaping...");
				}
				break;
			default:

				GrandHelper::WriteLine("Please choose the follow battle options.");
				break;
			}


			for (int i = 0; i < enemyTribe.GetMemberCount(); i++)
			{
				Gyun& enemy = enemyTribe.GetMember(i);

				if (enemy.IsAlive()) // Enemy Attacking
				{

					if (smokeActivated)
					{
						turnCount++;
						GrandHelper::WriteLine("Turn " + std::to_string(turnCount));

						GrandHelper::WriteLine("Passive Activated:");
						GrandHelper::WriteLine("You were shrouded in smoke. Enemy attack missed.");


					}
					else
					{
						turnCount++;
						GrandHelper::WriteLine("Turn " + std::to_string(turnCount));

						GrandHelper::WriteLine(enemy.GetName() + " has attacked. ");
						rDamagePercent = GrandHelper::RandomNumberGenerator(80, 120);
						rDamage = (enemy.GetAttack() * rDamagePercent) / 100;

						finalDamage = playerRef.TakeDamage(rDamage);


						GrandHelper::Write(playerRef.GetName() + " took " + std::to_string(finalDamage) + " damage.\n");
					}
				}


			}

			smokeActivated = false;

			if (debuffTimer > 0)
			{
				debuffTimer--;

				if (debuffTimer == 0)
				{
					enemyTribe.GetMember(debuffEnemyIdx).SetDefense(baseEnemyDefense);
				}
			}
			if (atkBoostTimer > 0)
			{
				atkBoostTimer--;

				if (atkBoostTimer == 0)
				{
					atkBoostAmount = 0;
				}
			}

			GrandHelper::UserInputString("Press enter to continue. ", true);

		}

		if (enemyTribe.isDefeated())
		{
			GrandHelper::ClearConsoleWindow();
			GrandHelper::WriteLine("Encounter Won!\n");

			totalReward = 0;

			for (int i = 0; i < enemyTribe.GetMemberCount(); i++)
			{
				totalReward += enemyTribe.GetMember(i).GenerateCrystalDrops();
			}

			GrandHelper::WriteLine("Crystals Earned: " + std::to_string(totalReward));

			if (playerRef.GetNation() == "Emzadi")
			{

				totalReward = (totalReward * 150) / 100;
				GrandHelper::WriteLine("Emzadi Bonus: 50% Bonus Crystals");
				GrandHelper::WriteLine("Crystals Earned: " + std::to_string(totalReward));
				
			}
			
			playerRef.AddCrystals(totalReward);

			currentTier++;
			if (currentTier > 3)
			{
				currentTier = 1;
			}
		
			int afterChoice = GrandHelper::UserInputInteger("1. Rest at Camp or 2. Continue On", 1, 2);

			if (afterChoice == 1)
			{
				playerRef.Heal(999);
				playerRef.RestoreSoul(999);
				GrandHelper::WriteLine("Resting at camp...");
				GrandHelper::UserInputString("Press enter to continue", true);
				GrandHelper::ClearConsoleWindow();
				return;
			}
			else
			{
				GrandHelper::WriteLine("Ascending to Tier " + std::to_string(currentTier));
				GrandHelper::UserInputString("Press Enter to continue.", true);
				keepExploring = true;
			}
		}
		else
		{
			GrandHelper::ClearConsoleWindow();
			GrandHelper::WriteLine("Encounter Lost");

			playerRef.Heal(999);
			playerRef.RestoreSoul(999);
			GrandHelper::Write(playerRef.GetName() + " was returned back to camp...");
			GrandHelper::ClearConsoleWindow();
			return;
		
		}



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


    	GrandHelper::WriteLine();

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

