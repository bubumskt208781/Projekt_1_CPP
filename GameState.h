#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <fstream>
#include <iostream>
#include <string>
#include "paletka.h"
#include "pilka.h"
#include "Stone.h"

struct BlockData {
    float x, y;
    int hp;
};

class GameState {
private:
    sf::Vector2f paddlePosition;   // pozycja paletki
    sf::Vector2f ballPosition;     // pozycja piłki
    sf::Vector2f ballVelocity;     // wektor prędkości piłki
    std::vector<BlockData> blocks; // lista stanów wszystkich klocków

public:
    void capture(const Paletka& pa, const Pilka& pi, const std::vector<Stone>& bloki);
    void print() const;
    bool saveToFile(const std::string& filename) const;
    bool loadFromFile(const std::string& filename);
    void apply(Paletka& p, Pilka& b, std::vector<Stone>& stones) const;

};

inline void GameState::capture(const Paletka& pa, const Pilka& pi, const std::vector<Stone>& bloki) {
    paddlePosition = sf::Vector2f({pa.getX(), pa.getY()});
    ballPosition   = sf::Vector2f({pi.getX(), pi.getY()});
    ballVelocity   = sf::Vector2f({pi.getVx(), pi.getVy()});

    // USUNIĘTO "std::vector<BlockData> blocks;" — teraz działamy na polu klasy!
    blocks.clear();

    for (const auto& b : bloki) {
        if (!b.isDestroyed()) {
            sf::Vector2f pos = b.getPosition();
            blocks.push_back({ pos.x, pos.y, b.getHP() });
        }
    }
}

inline void GameState::print() const {
    std::cout << "PADDLE: " << paddlePosition.x << " " << paddlePosition.y << "\n";
    std::cout << "BALL: " << ballPosition.x << " " << ballPosition.y
              << " | VEL: " << ballVelocity.x << " " << ballVelocity.y << "\n";
    std::cout << "BLOCKS: " << blocks.size() << "\n";
}

inline bool GameState::saveToFile(const std::string& filename) const {
    std::ofstream file(filename);
    if (!file.is_open())
        return false; // zabezpieczenie czy plik się otworzył

    file << "PADDLE " << paddlePosition.x << " " << paddlePosition.y << "\n";
    file << "BALL " << ballPosition.x << " " << ballPosition.y << " "
         << ballVelocity.x << " " << ballVelocity.y << "\n";
    file << "BLOCKS_COUNT " << blocks.size() << "\n";

    // Każdy blok w osobnej linijce: x y hp
    for (const auto& block : blocks) {
        file << block.x << " " << block.y << " " << block.hp << "\n";
    }

    file.close();
    return true;
}

inline bool GameState::loadFromFile(const std::string& filename)
{
    std::ifstream file(filename);
    if (!file.is_open())
        return false;

    std::string label; // zmienna pomocnicza na napisy "PADDLE", "BALL", "BLOCKS_COUNT"

    // 1. Wczytaj Paletke
    if (!(file >> label >> paddlePosition.x >> paddlePosition.y))
        return false;

    // 2. Wczytaj Pilke
    if (!(file >> label >> ballPosition.x >> ballPosition.y >> ballVelocity.x >> ballVelocity.y))
        return false;

    // 3. Wczytaj Bloki
    int blocksCount = 0;
    if (!(file >> label >> blocksCount))
        return false;

    blocks.clear(); // czyscimy stare dane
    for (int i = 0; i < blocksCount; ++i) {
        float x, y;
        int hp;
        if (!(file >> x >> y >> hp))
            return false;
        blocks.push_back({ x, y, hp });
    }

    file.close();
    return true;
}


inline void GameState::apply(Paletka& p, Pilka& b, std::vector<Stone>& stones) const 
{
    // 1. Ustawienie paletki i pilki
    p.setPosition(paddlePosition);
    b.reset(ballPosition, ballVelocity);

    // 2. Odtwarzanie blokow, wymiary jak podane w Game.cpp
    stones.clear();
    const float WIDTH = 800.f;
    const int ILOSC_KOLUMN = 6;
    const float ROZMIAR_BLOKU_Y = 20.f;
    const float ROZMIAR_BLOKU_X = (WIDTH - (ILOSC_KOLUMN - 1) * 2.f) / ILOSC_KOLUMN;

    sf::Vector2f size(ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y);

    for (const auto& data : blocks) {
        stones.emplace_back(sf::Vector2f(data.x, data.y), size, data.hp);
    }

}
