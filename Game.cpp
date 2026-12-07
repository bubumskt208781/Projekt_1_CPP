#include "Game.h"
#include <algorithm>
#include <iostream>
#include <optional>


const std::array<sf::Color, 4> Stone::m_colorLUT = {
    sf::Color::Transparent, // L = 0
    sf::Color::Red,         // L = 1
    sf::Color::Yellow,      // L = 2
    sf::Color::Blue         // L = 3
};  

Game::Game() :  m_paletka(320.f, 450.f, 100.f, 20.f, 8.f),
                m_pilka(300.f, 350.f, 4.f, -3.f, 8.f)
                
        {
            reset();
    
        }


void Game::reset()
{
    m_paletka = Paletka(400.f, 560.f, 100.f, 20.f, 8.f);
    m_pilka = Pilka(400.f, 450.f, 4.f, -3.f, 8.f);
    m_gameOver = false;
    m_klatkaDebug = 0;

    m_bloki.clear();

    const int ILOSC_KOLUMN = 6;
    const int ILOSC_WIERSZY = 7;
    const float ROZMIAR_BLOKU_Y = 20.f;
    const float ROZMIAR_BLOKU_X = (WIDTH - (ILOSC_KOLUMN - 1) * 2.f) / ILOSC_KOLUMN;

    m_bloki.reserve(ILOSC_KOLUMN * ILOSC_WIERSZY);

    for (int y = 0; y < ILOSC_WIERSZY; ++y)
    {
        for (int x = 0; x < ILOSC_KOLUMN; ++x)
        {
            float posX = x * (ROZMIAR_BLOKU_X + 2.f);
            float posY = y * (ROZMIAR_BLOKU_Y + 2.f) + 30.f;

            int L = (y < 1) ? 3 : (y < 3) ? 2 : 1;

            m_bloki.emplace_back(sf::Vector2f(posX, posY), sf::Vector2f(ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y), L);
        }
    }
}



void Game::update(sf::Time dt)
{
    (void)dt; 

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left))
    {
        m_paletka.moveLeft();
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right))
    {
        m_paletka.moveRight();
    }
    m_paletka.clampToBounds(WIDTH);

    m_pilka.move();
    m_pilka.collideWalls(WIDTH, HEIGHT);

    if (m_pilka.collidePaddle(m_paletka))
    {
        std::cout << "HIT PADDLE\n";
    }

    sf::FloatRect ballBounds(
        sf::Vector2f(m_pilka.getX() - m_pilka.getRadius(), m_pilka.getY() - m_pilka.getRadius()),
        sf::Vector2f(m_pilka.getRadius() * 2.f, m_pilka.getRadius() * 2.f)
    );

    for (auto& blok : m_bloki)
    {
        if (!blok.isDestroyed())
        {
            if (ballBounds.findIntersection(blok.getGlobalBounds()).has_value())
            {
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

    if (m_pilka.getY() - m_pilka.getRadius() > HEIGHT)
    {
        std::cout << "MISS! KONIEC GRY\n";
        m_gameOver = true;
    }

    m_klatkaDebug++;

    if (m_klatkaDebug >= 30)
    {
        std::cout << "x=" << m_pilka.getX()
                  << " y=" << m_pilka.getY()
                  << " vx=" << m_pilka.getVx()
                  << " vy=" << m_pilka.getVy() << std::endl;
        m_klatkaDebug = 0;
    }
}

void Game::render(sf::RenderTarget& target){


for (const auto& blok: m_bloki){

    blok.draw(target);

}

m_paletka.draw(target);
m_pilka.draw(target);

}

