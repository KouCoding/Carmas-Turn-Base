#include <iostream>
#include <string>
#include "GrandHelper.h"
#include "Game.h"
#include <ctime>
#include <iomanip>


int main()
{
 
    srand(static_cast<unsigned int>(time(nullptr)));
  
    Game newgame;

    newgame.Run();
        
  
    
   

    std::cin.get();
}
