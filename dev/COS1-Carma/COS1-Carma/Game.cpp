#include "GrandHelper.h"
#include <vector>
#include <string>
#include "Game.h"
#include "Emblem.h"
#include <fstream>
#include <sstream>
#include "Sound.h"


Game::Game() : isRunning(true), playerParty("") {} // Changed to only initialize isRunning and playerParty.

void Game::SaveGame() {
	
	if (playerParty.GetMemberCount() == 0)
	{
		GrandHelper::UserInputString("You must create a profile in order to save. <-", true);
		GrandHelper::ClearConsoleWindow();
		return;
	}
	else
	{
		std::ofstream outfile("savegame.txt"); // game save name

		if (!outfile.is_open())
		{
			GrandHelper::UserInputString("Error: Could not open save file for writing! <-", true);
			GrandHelper::ClearConsoleWindow();
			return;
		}
		else
		{
			Gyun& playerRef = playerParty.GetMember(0);

			// Line 1 Player Profile
			outfile << playerRef.GetName() << "|" << playerRef.GetNation() << "|" << playerRef.GetTrait() << "|" << playerRef.GetTribe() << "\n";

			// Line 2 Stats & Progress
			outfile << playerRef.GetHealth() << "|" << playerRef.GetMaxHealth() << "|" << playerRef.GetAttack() << "|" << playerRef.GetDefense() << "|"
				<< playerRef.GetSoul() << "|" << playerRef.GetMaxSoul() << "|" << playerRef.GetCrystals() << "|" << currentTier << "\n";

			// Line 3 Inventory Count
			outfile << playerRef.GetInventoryCount() << "\n";

			for (int i = 0; i < playerRef.GetInventoryCount(); i++)
			{
				outfile << playerRef.GetInventoryItem(i).GetName() << "|" << playerRef.GetInventoryItem(i).GetDescription() << "|" << playerRef.GetInventoryItem(i).GetItemType() << "|"
					<< playerRef.GetInventoryItem(i).GetEffect() << "|" << playerRef.GetInventoryItem(i).GetQuantity() << "|" << playerRef.GetInventoryItem(i).GetPrice() << "\n";
			}

			outfile.close();
			GrandHelper::UserInputString("Game Saved Successfully <-", true);
			GrandHelper::ClearConsoleWindow();
		}
	}
}

void Game::LoadGame() {

	std::ifstream inFile("savegame.txt");
	std::string line;

	if (!inFile.is_open())
	{
		GrandHelper::UserInputString("No save file found. Start a new character first <-", true);
		GrandHelper::ClearConsoleWindow();
		return;


	}
	else
	{
		std::getline(inFile, line);
		
		std::stringstream ss(line);	
		// Read First
		std::string name;
		std::string nation;
		std::string trait;
		std::string tribe;
		// Validate Second
		std::getline(ss, name, '|');
		std::getline(ss, nation, '|');
		std::getline(ss, trait, '|');
		std::getline(ss, tribe, '|');

		// Line 1 Player Profile
		if (name.empty())
		{
			GrandHelper::UserInputString("Corrupted save file! Load Aborted <-", true);
			inFile.close();
			return;

		}
		else
		{
			// Line 2 Stats
			try
			{
				std::getline(inFile, line);

				std::stringstream ssStats(line);
				// Read
				std::string hpStr;
				std::string maxHpStr;
				std::string atkStr;
				std::string defStr;
				std::string soulStr;
				std::string maxSoulStr;
				std::string crystalStr;
				std::string tierStr;
				// Validate
				std::getline(ssStats, hpStr, '|');
				std::getline(ssStats, maxHpStr, '|');
				std::getline(ssStats, atkStr, '|');
				std::getline(ssStats, defStr, '|');
				std::getline(ssStats, soulStr, '|');
				std::getline(ssStats, maxSoulStr, '|');
				std::getline(ssStats, crystalStr, '|');
				std::getline(ssStats, tierStr, '|');
				// Convert
				int hp = std::stoi(hpStr);
				int maxHp = std::stoi(maxHpStr);
				int atk = std::stoi(atkStr);
				int def = std::stoi(defStr);
				int soul = std::stoi(soulStr);
				int maxSoul = std::stoi(maxSoulStr);
				int crystals = std::stoi(crystalStr);
				int tier = std::stoi(tierStr);

				std::getline(inFile, line);

				int itemCount = std::stoi(line);

				if (itemCount >= 0)
				{
					// Create temp object with parsed values
					Gyun loadedplayer(nation, trait, tribe, name, hp, maxHp, atk, def, soul, maxSoul, crystals, tier);

					for (int i = 0; i < itemCount; i++)
					{
						std::getline(inFile, line);

						std::stringstream ssInv(line);

						std::string itemName;
						std::string itemDesc;
						std::string itemType;
						std::string effectStr;
						std::string qtyStr;
						std::string priceStr;

						std::getline(ssInv, itemName, '|');
						std::getline(ssInv, itemDesc, '|');
						std::getline(ssInv, itemType, '|');
						std::getline(ssInv, effectStr, '|');
						std::getline(ssInv, qtyStr, '|');
						std::getline(ssInv, priceStr, '|');

						int effect = std::stoi(effectStr);
						int qty = std::stoi(qtyStr);
						int price = std::stoi(priceStr);

						// Create temp object with parsed values
						Inventory loadedInventory(itemName, itemDesc, itemType, effect, qty, price);

						// add that obkect to player to read players inventory data correctly
						loadedplayer.AddItem(loadedInventory);
						
						playerParty.ClearParty();

						playerParty.AddMember(loadedplayer);

						currentTier = tier;

						inFile.close();

						GrandHelper::UserInputString("Game loaded successfully <-", true);
						GrandHelper::ClearConsoleWindow();
					}
				}
				
			}
			catch (const std::exception&)
			{
				GrandHelper::UserInputString("Corrupted save file. Load Aborted. <-", true);
				inFile.close();
				GrandHelper::ClearConsoleWindow();
				return;

			}

		}
	}
}

Tribe Game::CreateEnemyWave() 
{
	Tribe wave("Enemy Wave");

	switch (currentTier)
	{
	case 1:
	{
		// Tier 1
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
				GrandHelper::WriteLine(enemyTribe.GetMember(index).GetName() + " is already dead");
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

		// Starting Classes	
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
			GrandHelper::WriteLine("Nation Chosen... " + newPlayer.GetNation());
			
			if (newPlayer.GetNation() == "Emzadi") // Emzadi Class Starts with 2+ potions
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
			GrandHelper::UserInputString("Welcome To Grand World.. <-", true);
			GrandHelper::ClearConsoleWindow();
		}
		if (confirmChoice == 2)
		{

		}
	
	}
}

void Game::StartEncounter()
{

	bool keepExploring = true; // Keeps waves going after completion

	while (keepExploring)
	{
		// Global Variables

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

		int choice = 0;

		while (!playerParty.isDefeated() && !enemyTribe.isDefeated()) // Game Loop
		{

			// Battle Stage
			GrandHelper::ClearConsoleWindow();

			GrandHelper::WriteLine();
			// HUD
			// Enemy HUD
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
					GrandHelper::Write("HP: "); 
					GrandHelper::WriteColor(std::to_string(enemy.GetHealth()), 12, 22);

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
			GrandHelper::Write(" | Tier ");
			GrandHelper::WriteColor(std::to_string(currentTier) + "\n", 6);

			// Player HUD
			// Line 1 
			std::string prefix = "Name: " + playerRef.GetName() + " (";
			int prefiXLen = static_cast<int>(prefix.length());
			int nationLen = static_cast<int>(playerRef.GetNation().length());

			int nationColor = 7;
			if (playerRef.GetNation() == "Anssepu")
			{
				nationColor = 10;
			}
			else if (playerRef.GetNation() == "Emzadi")
			{
				nationColor = 14;
			}
			else if (playerRef.GetNation() == "JhalemasQu")
			{
				nationColor = 11;
			}
			else if (playerRef.GetNation() == "Bothimia")
			{
				nationColor = 4;
			}

			GrandHelper::Write(prefix);
			GrandHelper::WriteColor(playerRef.GetNation(), nationColor);
			GrandHelper::Write(")", 36 - prefiXLen - nationLen);
			GrandHelper::WriteLine("| 1. Attack");
			// Line 2
			GrandHelper::Write("Trait: " + playerRef.GetTrait(), 36);
			GrandHelper::WriteLine("| 2. Open Inventory");
			// Line 3
			std::string hpPart = "HP: " + std::to_string(playerRef.GetHealth()) + " Soul: ";
			GrandHelper::Write(hpPart);

			GrandHelper::WriteColor(std::to_string(playerRef.GetSoul()), 11, 36 - static_cast<int>(hpPart.length()));
			GrandHelper::WriteLine("| 3. Nation Skill");
			// Line 4
			if (atkBoostTimer > 0) // Visually Shows Damage Boost
			{
				GrandHelper::Write("ATK: " + std::to_string(playerRef.GetAttack()) + "(" + std::to_string(atkBoostAmount) + ")" + " DEF: " + std::to_string(playerRef.GetDefense()), 36);
				GrandHelper::WriteLine("| 4. Flee");
			}
			else
			{
				GrandHelper::Write("ATK: " + std::to_string(playerRef.GetAttack()) + " DEF: " + std::to_string(playerRef.GetDefense()), 36);
				GrandHelper::WriteLine("| 4. Flee");
			}
			// Line 5
			GrandHelper::Write("Crystals: "); 
			GrandHelper::WriteColor(std::to_string(playerRef.GetCrystals()), 14, 24);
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

						Sound::PlayHitSound();
						GrandHelper::WriteLine(playerRef.GetName() + " attacked.");
						rDamagePercent = GrandHelper::RandomNumberGenerator(90, 130);

						rDamage = ((playerRef.GetAttack() + atkBoostAmount ) * rDamagePercent) / 100;
						finalDamage = targetRef.TakeDamage(rDamage);

						GrandHelper::Write(targetRef.GetName() + " took ");
						GrandHelper::WriteColor(std::to_string(finalDamage), 12);
						GrandHelper::WriteLine(" damage.");

						enemyStunned = true;

						GrandHelper::UserInputString(targetRef.GetName() + " was stunned. <-", true);
					
						continue;

					}
					else
					{
						turnCount++;
						GrandHelper::WriteLine("Turn " + std::to_string(turnCount));

						Sound::PlayHitSound();
						GrandHelper::WriteLine(playerRef.GetName() + " attacked.");
						rDamagePercent = GrandHelper::RandomNumberGenerator(90, 130);

						rDamage = ((playerRef.GetAttack() + atkBoostAmount) * rDamagePercent) / 100;
						finalDamage = targetRef.TakeDamage(rDamage);

						GrandHelper::Write(targetRef.GetName() + " took ");
						GrandHelper::WriteColor(std::to_string(finalDamage), 12);
						GrandHelper::UserInputString(" damage. <-\n", true);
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
						Sound::PlayHitSound();
						GrandHelper::WriteLine(playerRef.GetName() + " attacked.");
						rDamagePercent = GrandHelper::RandomNumberGenerator(80, 120);
						rDamage = ((playerRef.GetAttack() + atkBoostAmount) * rDamagePercent) / 100;
						finalDamage = targetRef.TakeDamage(rDamage);

						GrandHelper::Write(targetRef.GetName() + " took ");
						GrandHelper::WriteColor(std::to_string(finalDamage), 12);
						GrandHelper::UserInputString(" damage. <-\n", true);

						smokeActivated = true;

					}
					else
					{

						Sound::PlayHitSound();
						GrandHelper::WriteLine(playerRef.GetName() + " attacked.");
						rDamagePercent = GrandHelper::RandomNumberGenerator(80, 120);
						rDamage = ((playerRef.GetAttack() + atkBoostAmount) * rDamagePercent) / 100;
						finalDamage = targetRef.TakeDamage(rDamage);

						GrandHelper::Write(targetRef.GetName() + " took ");
						GrandHelper::WriteColor(std::to_string(finalDamage), 12);
						GrandHelper::UserInputString(" damage. <-\n", true);

					}

				}
				else
				{

					turnCount++;
					GrandHelper::WriteLine("Turn " + std::to_string(turnCount));

					Sound::PlayHitSound();
					GrandHelper::WriteLine(playerRef.GetName() + " attacked.");
					rDamagePercent = GrandHelper::RandomNumberGenerator(80, 120);
					rDamage = ((playerRef.GetAttack() + atkBoostAmount) * rDamagePercent) / 100;
					finalDamage = targetRef.TakeDamage(rDamage);

					GrandHelper::Write(targetRef.GetName() + " took ");
					GrandHelper::WriteColor(std::to_string(finalDamage), 12);
					GrandHelper::UserInputString(" damage. <-\n", true);

				}

				break;

			}
			case 2: // Option 2: Open Inventory

				// Opens player inventory to use items.
			{

				if (playerRef.GetInventoryCount() == 0)
				{
					Sound::PlayInventorySound();
					GrandHelper::UserInputString("Your bag is empty! <-", true);
					continue;
				}
				else
				{
					GrandHelper::WriteLine("0. Cancel / Back.");

					// Grabs players inventory
					for (int i = 0; i < playerRef.GetInventoryCount(); i++)
					{
						Inventory& item = playerRef.GetInventoryItem(i);
						Sound::PlayInventorySound();
						GrandHelper::WriteLine(std::to_string(i + 1) + ". " + item.GetName() + "(x" + std::to_string(item.GetQuantity()) + ") " + item.GetDescription());
					
					}

					int choice = GrandHelper::UserInputInteger("Choose item (0 to cancel): ", 0, playerRef.GetInventoryCount());

					if (choice == 0)
					{
						continue;
					}
					else
					{
						Inventory& chosenItem = playerRef.GetInventoryItem(choice - 1); // converts to a 0 based index for choice

						if (!chosenItem.UseOne())
						{
							GrandHelper::UserInputString("None Remaining! <-", true);
							continue;
						}
						else
						{
							turnCount++;
							
							if (chosenItem.GetItemType() == "Heal")
							{
								Sound::PlayHealSound();
								GrandHelper::Write("Healed for ");
								GrandHelper::WriteColor(std::to_string(playerRef.Heal(chosenItem.GetEffect())), 14);
								GrandHelper::UserInputString(" HP <-", true);
							}
							if (chosenItem.GetItemType() == "Bomb")
							{
								for (int i = 0; i < enemyTribe.GetMemberCount(); i++)
								{
									enemyTribe.GetMember(i).TakeDamage(chosenItem.GetEffect());
									Sound::PlayBombSound();
									GrandHelper::Write(enemyTribe.GetMember(i).GetName() + " took ");
									GrandHelper::WriteColor(std::to_string(chosenItem.GetEffect()), 12);
									GrandHelper::UserInputString(" damage. <-\n", true);
								}
							}
							if (chosenItem.GetItemType() == "Trap")
							{
								trapActivated = true;
								Sound::PlayTrapSound();
								GrandHelper::UserInputString("Snare Trap set. Enemies will be immobilized this turn! <-", true);
							}
							if (chosenItem.GetItemType() == "Boost")
							{
								atkBoostAmount = chosenItem.GetEffect();
								atkBoostTimer = 3; // 3 turns
								Sound::PlayAtkBoostSound();
								GrandHelper::UserInputString("Your attack has been boosted by " + std::to_string(chosenItem.GetEffect()) + " for 3 turns. <-", true);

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
						GrandHelper::Write("Healed for ");
						GrandHelper::WriteColor(std::to_string(heals), 10);
						GrandHelper::UserInputString(" <-", true);
						playerRef.Heal(heals);
					}
					else
					{
						GrandHelper::UserInputString("No Soul <-", true);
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
							rDamage = GrandHelper::RandomNumberGenerator(80, 120);

							int flash = (rDamage * 90) / 100;
							GrandHelper::WriteLine("Alchemical Flash");
							GrandHelper::UserInputString(targetRef.GetName() + " took " + std::to_string(flash) + " damage. <-\n", true);
							targetRef.TakeDamage(flash);

							debuffEnemyIdx = targetIdx;
							baseEnemyDefense = targetRef.GetDefense();

							GrandHelper::UserInputString(targetRef.GetName() + " Defense Decreased <-", true);
							targetRef.SetDefense(baseEnemyDefense - 2);
							debuffTimer = 2;
						}
						else
						{
							GrandHelper::UserInputString("No Soul <-.", true);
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
							GrandHelper::UserInputString(targetRef.GetName() + " took " + std::to_string(rDamage) + " damage. <-\n", true);
							targetRef.TakeTrueDamage(rDamage);

						}
						else
						{
							GrandHelper::UserInputString("No Soul <-", true);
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
								GrandHelper::UserInputString(enemyTribe.GetMember(i).GetName() + " took " + std::to_string(finalDamage) + " damage. <-\n", true);

								enemyTribe.GetMember(i).TakeDamage(finalDamage);

							}

						}

						// Self Damage
						int selfD = GrandHelper::RandomNumberGenerator(1, 10);
						GrandHelper::WriteLine("Self Damage Taken " + std::to_string(selfD));
						playerRef.TakeTrueDamage(selfD);
					}
					else
					{

						GrandHelper::WriteLine("No Soul <-", true);
						continue;
					}
				}

				break;

			case 4: // Flee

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
					GrandHelper::UserInputString("The enemy blocks you from escaping... <- ", true);
				}
				break;
			default:

				GrandHelper::WriteLine("Please choose the follow battle options.");
				break;
			}

			// Enemy Attacking

			for (int i = 0; i < enemyTribe.GetMemberCount(); i++)
			{
				Gyun& enemy = enemyTribe.GetMember(i);

				if (enemy.IsAlive()) 
				{

					if (smokeActivated)
					{
						turnCount++;
						GrandHelper::WriteLine("Turn " + std::to_string(turnCount));

						GrandHelper::WriteLine("Passive Activated:");
						GrandHelper::UserInputString("You were shrouded in smoke. Enemy attack missed. <-", true);

					}
					else if (trapActivated)
					{
						turnCount++;
						GrandHelper::WriteLine("Turn " + std::to_string(turnCount));
						GrandHelper::UserInputString("Snare Trap set. " + enemyTribe.GetMember(i).GetName() + " will be immobilized this turn! <-", true);
					}
					else
					{
						turnCount++;
						GrandHelper::WriteLine("Turn " + std::to_string(turnCount));

						Sound::PlayGetHitSound();
						GrandHelper::WriteLine(enemy.GetName() + " has attacked. ");
						rDamagePercent = GrandHelper::RandomNumberGenerator(80, 120);
						rDamage = (enemy.GetAttack() * rDamagePercent) / 100;

						finalDamage = playerRef.TakeDamage(rDamage);

						GrandHelper::Write(playerRef.GetName() + " took "); 
						GrandHelper::WriteColor(std::to_string(finalDamage), 12);
						GrandHelper::UserInputString(" damage. <-\n", true);
					}
				}


			}

			// turns smoke and trap effects off
			smokeActivated = false;
			trapActivated = false;
	        // Timers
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

			GrandHelper::UserInputString("Hint: Hi. <-", true);
		
		}

		if (!enemyTribe.isDefeated()) // Enemy Wins
		{
			GrandHelper::ClearConsoleWindow();
			Sound::PlayGameOver();
			GrandHelper::WriteColor("Encounter Lost", 12);
			
			playerRef.Heal(999);
			playerRef.RestoreSoul(999);
			GrandHelper::UserInputString(playerRef.GetName() + " was returned back to camp... <-", true);
			GrandHelper::ClearConsoleWindow();
			return;
		
		}
		else
		{
			GrandHelper::ClearConsoleWindow();
			Sound::PlayVictorySound();
			GrandHelper::WriteColor("Encounter Won!", 10);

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
				GrandHelper::Write("Crystals Earned: ");
				GrandHelper::WriteColor(std::to_string(totalReward), 14);
				GrandHelper::UserInputString(" <-", true);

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
				GrandHelper::UserInputString("Resting at camp... <-", true);
				GrandHelper::ClearConsoleWindow();
				return;
			}
			else
			{
				GrandHelper::Write("Ascending to Tier "); 
				GrandHelper::WriteColor(std::to_string(currentTier), 6);
				GrandHelper::UserInputString(" <-", true);
				keepExploring = true;
			}
		}



	}

}


void Game::DisplayMainMenu() const 
{
	Emblem::ShowGrandWorldTitle();

	GrandHelper::WriteLine("\n");
	GrandHelper::Write("| 1. Start Encounter. \n");  
	GrandHelper::Write("| 2. Display Party. \n");
	GrandHelper::Write("| 3. Merchant Shop. \n");
	GrandHelper::Write("| 4. Create Character. \n");
	GrandHelper::Write("| 5. Exit Game. \n");
	GrandHelper::Write("\n| 6.Save ");
	GrandHelper::Write("| 7.Load \n");
}


void Game::Run()
{
	while (isRunning != false)
	{
		Game::DisplayMainMenu();

    	GrandHelper::WriteLine();

		int choice = GrandHelper::UserInputInteger("Choose the following options. ", 1, 7);
		GrandHelper::WriteLine("Hint: <- (Means to press the enter key)");

		switch (choice)
		{
		case 1:

			if (playerParty.GetMemberCount() == 0)
			{
				GrandHelper::UserInputString("Please create a character before beginning your adventure. <-", true);
				GrandHelper::ClearConsoleWindow();
			}
			else
			{
				Game::StartEncounter();
			}
			break;

		case 2:

			if (playerParty.GetMemberCount() == 0)
			{
				GrandHelper::UserInputString("Please create a character before beginning your adventure. <-", true);
				GrandHelper::ClearConsoleWindow();
			}
			else
			{
				playerParty.DisplayParty();
				GrandHelper::UserInputString("Looking Sharp <-", true);
				GrandHelper::ClearConsoleWindow();
			}
			break;

		case 3:

			if (playerParty.GetMemberCount() == 0)
			{
				GrandHelper::UserInputString("Please create a character before beginning your adventure. <-", true);
				GrandHelper::ClearConsoleWindow();
			}
			else
			{
				OpenMerchantShop();
			}

			break;
		case 4:

			Game::CreatePlayerCreation();

			break;

		case 5:

			GrandHelper::UserInputString("The battle continues another time... <-", true);
			isRunning = false;
			break;

		case 6:

			Game::SaveGame();

			break;

		case 7:

			Game::LoadGame();

			break;

		default:

			GrandHelper::WriteLine("Invalid choice option. Please Try again. ");
			break;
		}
	}
}

// Merchant Shop

void Game::OpenMerchantShop() {

	Gyun& playerRef = playerParty.GetMember(0);

	std::vector<Inventory> shopStock;

	Inventory healthPotion("Health Potion", "Health Potion. Regenerates 20HP.", "Heal", 20, 1, 10);
	Inventory bomb("Fire Bomb", "An Explosive. Enemies might want to take cover.", "Bomb", 25, 1, 20);
	Inventory trap("Snare Trap", "A Trap. Watch your feet!", "Trap", 0, 1, 15);
	Inventory atkBoost("Damage Booster", "Damage Booster. Grow your strength! (Temporary)", "Boost", 5, 1, 25);

	shopStock.push_back(healthPotion);
	shopStock.push_back(bomb);
	shopStock.push_back(trap);
	shopStock.push_back(atkBoost);

	bool shopping = true;

	while (shopping)
	{
		GrandHelper::ClearConsoleWindow();
		
		// Shop Display
		GrandHelper::WriteLine("---------------------------");
		GrandHelper::Write("|      ", 26);
		GrandHelper::WriteLine("|");
		GrandHelper::Write("| Player Crystals: " + std::to_string(playerRef.GetCrystals()), 26);
		GrandHelper::WriteLine("|");
		GrandHelper::Write("| 0. Leave", 26);
		GrandHelper::WriteLine("|");
		GrandHelper::WriteLine("---------------------------");

		for (int i = 0; i < 5; i++)
		{
			GrandHelper::WriteLine();
		}

		GrandHelper::WriteLine("                                          __________   __________                                       ");
		GrandHelper::WriteLine("                      ------  |        | |          | |          \\                                ");
		GrandHelper::WriteLine("                     /        |        | |          | |           |                         ");
		GrandHelper::WriteLine("                    |         |        | |          | |           |                        ");
		GrandHelper::WriteLine("                     \\______  |        | |          | |          /                                 ");
		GrandHelper::WriteLine("                            | |--------| |          | |----------                                           ");
		GrandHelper::WriteLine("                            | |        | |          | |                                  ");
		GrandHelper::WriteLine("                           /  |        | |          | |                                   ");
		GrandHelper::WriteLine("                    --------  |        | |__________| |   CARMA INC.                                                 ");
		GrandHelper::WriteLine("                                                                  ");

		GrandHelper::WriteLine("            ---------------------------------------------------------------\n\n");
		

		for (int i = 0; i < shopStock.size(); i++)
		{
			GrandHelper::Write("\n" + std::to_string(i + 1) + ". Item Name: " + shopStock[i].GetName() + 
				"\n Item Price: " + std::to_string(shopStock[i].GetPrice()) + "\n Item Desc: " + shopStock[i].GetDescription());
		}

		GrandHelper::WriteLine("\n\n\n\n           ---------------------------------------------------------------");
		
		int choice = GrandHelper::UserInputInteger("Choice? ", 0 ,static_cast<int>(shopStock.size()));

		if (choice == 0)
		{
			GrandHelper::ClearConsoleWindow();
			shopping = false;

		}
		else
		{

			Inventory selectedItem = shopStock.at(choice - 1);

			if (playerRef.SpendCrystals(selectedItem.GetPrice()))
			{
				playerRef.AddItem(selectedItem);
				GrandHelper::UserInputString("Purchased " + selectedItem.GetName() + "!", true);
			}
		
		}
		
	}
}

