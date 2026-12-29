#include "Tribe.h"


Tribe::Tribe(std::string name) : tribeName(name) {}

void Tribe::AddMember(const Gyun& newMember) 
{
	members.push_back(newMember);
}

Gyun& Tribe::GetMember(int index) 
{
	return members.at(index);
}

int Tribe::GetMemberCount() const 
{			 
	return static_cast<int>(members.size());
}
	
std::string Tribe::GetTribeName() const 
{
	return tribeName;
}

bool Tribe::isDefeated() const 
{
	for (const Gyun& member : members) {
		
		if (member.IsAlive() == true)
		{
			return false;
		}
		
	
	}

	return true;
}

void Tribe::DisplayParty() const 
{	

	for ( const Gyun& member : members) 
	{
		member.DisplayStats();
	}
}

void Tribe::ClearParty() {
	
	members.clear();
}
