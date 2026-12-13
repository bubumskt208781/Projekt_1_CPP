#include "Game.h"
#include "Config.h"
#include "GameState.h"
#include <algorithm>

Game::Game()
    : m_paletka(Config::PADDLE_START_X, Config::PADDLE_START_Y,
                Config::PADDLE_WIDTH, Config::PADDLE_HEIGHT, Config::PADDLE_SPEED),
      m_pilka(Config::BALL_START_X, Config::BALL_START_Y,
              Config::BALL_START_VX, Config::BALL_START_VY, Config::BALL_RADIUS)
{
    reset();
}

void Game::reset()
{
    m_paletka.setPosition({Config::PADDLE_START_X, Config::PADDLE_START_Y});
    m_pilka.reset({Config::BALL_START_X, Config::BALL_START_Y},
                  {Config::BALL_START_VX, Config::BALL_START_VY});

    m_score = 0;
    m_gameOver = false;
    m_victory = false;
    m_bloki.clear();
    m_bloki.reserve(Config::BLOCK_COLS * Config::BLOCK_ROWS);

    for (int y = 0; y < Config::BLOCK_ROWS; ++y) {
        for (int x = 0; x < Config::BLOCK_COLS; ++x) {
            float posX = x * (Config::BLOCK_WIDTH + Config::BLOCK_GAP);
            float posY = y * (Config::BLOCK_HEIGHT + Config::BLOCK_GAP) + Config::BLOCK_TOP_OFFSET;
            int hp = (y < 1) ? 3 : (y < 3) ? 2 : 1;

            m_bloki.emplace_back(
                sf::Vector2f(posX, posY),
                sf::Vector2f(Config::BLOCK_WIDTH, Config::BLOCK_HEIGHT),
                hp
            );
        }
    }
}

void Game::update(float dt, PaddleMove moveDir)
{
    if (m_gameOver || m_victory || dt <= 0.f) {
        return;
    }

    if (dt > Config::MAX_DT) {
        dt = Config::MAX_DT;
    }

    if (moveDir == PaddleMove::Left) {
        m_paletka.moveLeft(dt);
    }
    else if (moveDir == PaddleMove::Right) {
        m_paletka.moveRight(dt);
    }
    m_paletka.clampToBounds(Config::WINDOW_WIDTH);

    m_pilka.move(dt);
    m_pilka.collideWalls(Config::WINDOW_WIDTH);
    m_pilka.collidePaddle(m_paletka);

    for (auto& blok : m_bloki) {
        if (!blok.isDestroyed() && m_pilka.collideBlock(blok.getGlobalBounds())) {
            blok.trafienie();
            m_score += Config::POINTS_PER_HIT;
            if (blok.isDestroyed()) {
                m_score += Config::POINTS_PER_DESTROY;
            }
            break;
        }
    }

    m_bloki.erase(
        std::remove_if(m_bloki.begin(), m_bloki.end(),
            [](const Stone& s) { return s.isDestroyed(); }),
        m_bloki.end()
    );

    if (m_bloki.empty()) {
        m_victory = true;
        return;
    }

    if (m_pilka.getY() - m_pilka.getRadius() > Config::WINDOW_HEIGHT) {
        m_gameOver = true;
    }
}

void Game::render(sf::RenderTarget& target) const
{
    for (const auto& blok : m_bloki) {
        blok.draw(target);
    }
    m_paletka.draw(target);
    m_pilka.draw(target);
}

bool Game::saveToFile(const std::string& filename) const
{
    GameState state;
    state.capture(m_paletka, m_pilka, m_bloki, m_score);
    return state.saveToFile(filename);
}

bool Game::loadFromFile(const std::string& filename)
{
    GameState state;
    if (!state.loadFromFile(filename)) {
        return false;
    }
    state.apply(m_paletka, m_pilka, m_bloki, m_score);
    m_gameOver = false;
    m_victory = m_bloki.empty();
    return true;
}