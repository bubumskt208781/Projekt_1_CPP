#include "GameState.h"
#include "Config.h"
#include <iostream>
#include <fstream>

void GameState::capture(const Paletka& pa, const Pilka& pi, const std::vector<Stone>& bloki, int currentScore)
{
    score          = currentScore;
    paddlePosition = {pa.getX(), pa.getY()};
    ballPosition   = {pi.getX(), pi.getY()};
    ballVelocity   = {pi.getVx(), pi.getVy()};

    blocks.clear();
    for (const auto& b : bloki) {
        if (!b.isDestroyed()) {
            sf::Vector2f pos = b.getPosition();
            blocks.push_back({pos.x, pos.y, b.getHP()});
        }
    }
}

void GameState::print() const
{
    std::cout << "SCORE: " << score << "\n";
    std::cout << "PADDLE: " << paddlePosition.x << " " << paddlePosition.y << "\n";
    std::cout << "BALL: " << ballPosition.x << " " << ballPosition.y
              << " | VEL: " << ballVelocity.x << " " << ballVelocity.y << "\n";
    std::cout << "BLOCKS: " << blocks.size() << "\n";
}

bool GameState::saveToFile(const std::string& filename) const
{
    std::ofstream file(filename);
    if (!file.is_open())
        return false;

    file << "SCORE " << score << "\n";
    file << "PADDLE " << paddlePosition.x << " " << paddlePosition.y << "\n";
    file << "BALL " << ballPosition.x << " " << ballPosition.y << " "
         << ballVelocity.x << " " << ballVelocity.y << "\n";
    file << "BLOCKS_COUNT " << blocks.size() << "\n";

    for (const auto& block : blocks) {
        file << block.x << " " << block.y << " " << block.hp << "\n";
    }

    return true;
}

bool GameState::loadFromFile(const std::string& filename)
{
    std::ifstream file(filename);
    if (!file.is_open())
        return false;

    std::string label;

    if (!(file >> label >> score) || label != "SCORE")
        return false;

    if (!(file >> label >> paddlePosition.x >> paddlePosition.y) || label != "PADDLE")
        return false;

    if (!(file >> label >> ballPosition.x >> ballPosition.y >> ballVelocity.x >> ballVelocity.y) || label != "BALL")
        return false;

    int blocksCount = 0;
    if (!(file >> label >> blocksCount) || label != "BLOCKS_COUNT" || blocksCount < 0)
        return false;

    blocks.clear();
    for (int i = 0; i < blocksCount; ++i) {
        float x, y;
        int hp;
        if (!(file >> x >> y >> hp))
            return false;
        blocks.push_back({x, y, hp});
    }

    return true;
}

void GameState::apply(Paletka& p, Pilka& b, std::vector<Stone>& stones, int& outScore) const
{
    outScore = score;
    p.setPosition(paddlePosition);
    b.reset(ballPosition, ballVelocity);

    stones.clear();
    const sf::Vector2f size(Config::BLOCK_WIDTH, Config::BLOCK_HEIGHT);

    for (const auto& data : blocks) {
        stones.emplace_back(sf::Vector2f(data.x, data.y), size, data.hp);
    }
}