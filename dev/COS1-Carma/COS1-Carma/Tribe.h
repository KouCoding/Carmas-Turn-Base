#pragma once
#include <string>
#include "GrandHelper.h"
#include "Gyun.h"
#include <vector>

class Tribe {
private:

	std::string tribeName;
	std::vector<Gyun> members;
	

public:

	Tribe(std::string name= "Soleema B");

	// Party Management / Actions

	void AddMember(const Gyun& newMember);

	Gyun& GetMember(int index); // no const This is so combat can modify the data.

	int GetMemberCount() const; // for Game to know how many fighters there are.

	void ClearParty();

	// Status & Currency / Getters

	std::string GetTribeName() const;

	bool isDefeated() const;

	void DisplayParty() const;

	
};