#include <iostream>
#include <string>
#include "GrandHelper.h"
#include "Game.h"
#include <ctime>
#include <iomanip>


int main()
{
    SetConsoleOutputCP(CP_UTF8); // Take this off in case Teach uses this file this is so it looks good to me
    srand(static_cast<unsigned int>(time(nullptr)));
  
    Game newgame;

    newgame.Run();
        
        
   

    std::cin.get();
}
