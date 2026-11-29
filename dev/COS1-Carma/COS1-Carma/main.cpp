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
    
    GrandHelper::WriteLine(" Anssepu", 25);
    GrandHelper::WriteLine("Emzadi", 25);
    GrandHelper::WriteLine("JhalemasQu", 25);
    GrandHelper::WriteLine("Bothimia");

    GrandHelper::WriteLine("_________", 25);
    GrandHelper::WriteLine("_______", 25);
    GrandHelper::WriteLine("___________", 25);
    GrandHelper::WriteLine("_________");

    GrandHelper::WriteLine();






    std::cin.get();
}
