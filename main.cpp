#include <iostream>
#include "Config.h"
#include "Game.h"

int main()
{
    if (!Config::loadFromFile("config.txt")) 
    {
        std::cerr << "Nie mozna wczytaz pliku konfiguracyjnego. Uzywane są wartosci domyslne.\n";
    }

    Game game;
    game.run();

    return 0;
}