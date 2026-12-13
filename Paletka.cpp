#include "Paletka.h"

Paletka::Paletka(float startX, float startY, float startW, float startH, float startV)
    : x(startX), y(startY), szerokosc(startW), wysokosc(startH), predkosc(startV) 
    
{

    shape.setSize({szerokosc, wysokosc});
    shape.setOrigin({szerokosc / 2.f, wysokosc / 2.f});
    shape.setPosition({x, y});
    shape.setFillColor(sf::Color::Cyan);

}

void Paletka::moveLeft(float dt) {
    x -= predkosc * dt;
    shape.setPosition({x, y});
}

void Paletka::moveRight(float dt) {
    x += predkosc * dt;
    shape.setPosition({x, y});
}

void Paletka::clampToBounds(float width) {
    if (x - szerokosc / 2.f < 0.f) {
        x = szerokosc / 2.f;
    } else if (x + szerokosc / 2.f > width) {
        x = width - szerokosc / 2.f;
    }
    shape.setPosition({x, y});
}

void Paletka::draw(sf::RenderTarget& target) const {
    target.draw(shape);
}

void Paletka::setPosition(sf::Vector2f pos) {
    x = pos.x;
    y = pos.y;
    shape.setPosition({x, y});
}

