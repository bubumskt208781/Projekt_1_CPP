#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include "Paletka.h"
#include "Pilka.h"
#include "Stone.h"

struct BlockData {
    float x, y;
    int hp;
};

class GameState {
private:
    int score = 0; // punktacja
    sf::Vector2f paddlePosition;   // pozycja paletki
    sf::Vector2f ballPosition;     // pozycja piłki
    sf::Vector2f ballVelocity;     // wektor prędkości piłki
    std::vector<BlockData> blocks; // lista stanów wszystkich klocków

public:
    void capture(const Paletka& pa, const Pilka& pi, const std::vector<Stone>& bloki, int currentScore);
    void print() const;
    bool saveToFile(const std::string& filename) const;
    bool loadFromFile(const std::string& filename);
    void apply(Paletka& p, Pilka& b, std::vector<Stone>& stones, int& outScore) const;

    int getScore() const { return score; }
};

