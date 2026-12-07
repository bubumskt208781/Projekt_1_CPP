#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "paletka.h"
#include "pilka.h"
#include "Stone.h"

class Game
{
private:
    const float WIDTH = 800.f;
    const float HEIGHT = 600.f;

    Paletka m_paletka;
    Pilka m_pilka;
    std::vector<Stone> m_bloki;

    int m_klatkaDebug = 0;

    bool m_gameOver = false;
    


public:
    Game();
    void reset();
    void update(sf::Time dt);
    void render(sf::RenderTarget& target);
    bool isGameOver() const { return m_gameOver; }

    //dopisujemy gettery 1.12.26 pod funkcje Gamestate.h

    Paletka& getPaletka() {return m_paletka;}
    Pilka& getPilka() {return m_pilka;}
    std::vector<Stone>& getBloki() {return m_bloki;}

    sf::Vector2f getBlockSize() const
    {
        const int ILOSC_KOLUMN = 6;
        const float ROZMIAR_BLOKU_Y = 20.f;
        return { (WIDTH - (ILOSC_KOLUMN - 1) * 2.f) / ILOSC_KOLUMN, ROZMIAR_BLOKU_Y };
    }

    void clearGameOver() { m_gameOver = false; }


};