#include "Stone.h"

const std::array<sf::Color, 4> Stone::m_colorLUT = {
    sf::Color::Transparent, // L = 0
    sf::Color::Red,         // L = 1
    sf::Color::Yellow,      // L = 2
    sf::Color::Blue         // L = 3
};

Stone::Stone(sf::Vector2f startPos, sf::Vector2f rozmiar, int l)
    : m_punktyZycia(l>0 ? l : 0), m_jestZniszczony(l<=0)
{
    setPosition(startPos);
    setSize(rozmiar);
    setOutlineThickness(2.f);
    setOutlineColor(sf::Color::Black);
    aktualizujKolor();
}

void Stone::trafienie()
{
    if (m_jestZniszczony) return;

    m_punktyZycia -= 1;

    if (m_punktyZycia <= 0) {
        m_punktyZycia = 0;
        m_jestZniszczony = true;
    }
    aktualizujKolor();
}

void Stone::aktualizujKolor()
{
    int idx = m_punktyZycia;
    if (idx < 0) idx = 0;
    if (idx >= static_cast<int>(m_colorLUT.size())) {
        idx = static_cast<int>(m_colorLUT.size()) - 1;
    }
    setFillColor(m_colorLUT[idx]);
}

void Stone::draw(sf::RenderTarget& target) const
{
    if (!m_jestZniszczony) {
        target.draw(*this);
    }
}