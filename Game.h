#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <cstddef>
#include <string>
#include "paletka.h"
#include "pilka.h"
#include "Stone.h"

enum class PaddleMove {None, Left, Right};

class Game {
private:
    Paletka m_paletka;
    Pilka m_pilka;
    std::vector<Stone> m_bloki;
    bool m_gameOver = false;
    int m_score = 0;
    bool m_victory = false;
    
public:

    Game();
    void reset();
    void update(float dt, PaddleMove moveDir = PaddleMove::None);
    void render(sf::RenderTarget& target) const;

    bool saveToFile(const std::string& filename) const;
    bool loadFromFile(const std::string& filename);

    bool isGameOver() const { return m_gameOver; }
    bool isVictory() const { return m_victory; }
    int getScore() const { return m_score; }

    const Paletka& getPaletka() { return m_paletka; }
    const Pilka& getPilka() { return m_pilka; }
    std::size_t getBlockCount() const { return m_bloki.size(); }

};