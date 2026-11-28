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

public:

	Game();

	void Run();
};