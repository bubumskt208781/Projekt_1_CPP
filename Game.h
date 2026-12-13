#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "paletka.h"
#include "pilka.h"
#include "Stone.h"

class Game
{
private:

    Paletka m_paletka;
    Pilka m_pilka;
    std::vector<Stone> m_bloki;
    bool m_gameOver = false;
    
public:

    Game();
    void reset();
    void update(sf::Time dt);
    void render(sf::RenderTarget& target) const;

    bool isGameOver() const { return m_gameOver; }
    void clearGameOver() { m_gameOver = false; }

    Paletka& getPaletka() { return m_paletka; }
    Pilka& getPilka() { return m_pilka; }
    std::vector<Stone>& getBloki() { return m_bloki; }

};