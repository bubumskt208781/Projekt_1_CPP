#pragma once
#include <SFML/Graphics.hpp>
#include <array> // Użyjemy std::array zamiast std::vector


class Stone : public sf::RectangleShape
{
    private:
    int m_punktyZycia;  
    bool m_jestZniszczony;
    static const std::array<sf::Color, 4> m_colorLUT;

    public:
    Stone(sf::Vector2f startPos, sf::Vector2f rozmiar, int l) 
        : m_punktyZycia(l), m_jestZniszczony(false) 
    {
        this->setPosition(startPos);
        this->setSize(rozmiar);
        this->setOutlineThickness(2.f);
        this->setOutlineColor(sf::Color::Black);
        
        aktualizujKolor(); //jakis kolor

    }

    void trafienie() {
        if (m_jestZniszczony) return; 

        m_punktyZycia = m_punktyZycia - 1;
        aktualizujKolor();

        if (m_punktyZycia <= 0) {
            m_jestZniszczony = true;
        }
    }

    void aktualizujKolor() {
        
        if (m_punktyZycia >= 0 && m_punktyZycia < 4) {
            this->setFillColor(m_colorLUT[m_punktyZycia]);
        }
    }

    bool isDestroyed() const {
        return m_jestZniszczony;
    }

    void draw(sf::RenderTarget &target) const{

        if (m_jestZniszczony==false){

            target.draw(*this);

        }

    }

    int getHP() const {
        return m_punktyZycia;
    }

};
