#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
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
    
public:

    Game();
    void reset();
    void update(float dt, PaddleMove moveDir = PaddleMove::None);
    void render(sf::RenderTarget& target) const;

    bool saveToFile(const std::string& filename) const;
    bool loadFromFile(const std::string& filename);

    bool isGameOver() const { return m_gameOver; }
    void clearGameOver() { m_gameOver = false; }

    const Paletka& getPaletka() { return m_paletka; }
    const Pilka& getPilka() { return m_pilka; }
    std::size_t getBlockCount() const { return m_bloki.size(); }

};