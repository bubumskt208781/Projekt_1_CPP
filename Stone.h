#pragma once
#include <SFML/Graphics.hpp>
#include <array> // Użyjemy std::array zamiast std::vector


class Stone : public sf::RectangleShape
{
private:
    int m_punktyZycia;  
    bool m_jestZniszczony;
    static const std::array<sf::Color, 4> m_colorLUT;
    
    void aktualizujKolor();

public:
    Stone(sf::Vector2f startPos, sf::Vector2f rozmiar, int l);

    void trafienie();
    bool isDestroyed() const {return m_jestZniszczony;}
    void draw(sf::RenderTarget &target) const;
    int getHP() const {return m_punktyZycia;}

};
