#include "Game.h"
#include "Config.h"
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
    m_gameOver = false;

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

void Game::update(sf::Time dt)
{
    (void)dt;

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) {
        m_paletka.moveLeft();
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) {
        m_paletka.moveRight();
    }
    m_paletka.clampToBounds(Config::WINDOW_WIDTH);

    m_pilka.move();
    m_pilka.collideWalls(Config::WINDOW_WIDTH);
    m_pilka.collidePaddle(m_paletka);

    sf::FloatRect ballBounds(
        {m_pilka.getX() - m_pilka.getRadius(), m_pilka.getY() - m_pilka.getRadius()},
        {m_pilka.getRadius() * 2.f, m_pilka.getRadius() * 2.f}
    );

    for (auto& blok : m_bloki) {
        if (!blok.isDestroyed()) {
            if (ballBounds.findIntersection(blok.getGlobalBounds()).has_value()) {
                blok.trafienie();
                m_pilka.bounceY();
                break;
            }
        }
    }

    m_bloki.erase(
        std::remove_if(m_bloki.begin(), m_bloki.end(),
            [](const Stone& s) { return s.isDestroyed(); }),
        m_bloki.end()
    );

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