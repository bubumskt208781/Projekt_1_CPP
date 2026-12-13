#pragma once
#include <SFML/Graphics.hpp>



class Paletka {

private:
    float x;
    float y;
    float szerokosc;
    float wysokosc;
    float predkosc; //zmiana na px/s, nie px/klatke
    sf::RectangleShape shape;

public:
    Paletka(float startX, float startY, float startW, float startH, float startV);

    void moveLeft(float dt);
    void moveRight(float dt);
    void clampToBounds(float width);
    void draw(sf::RenderTarget& target) const;
    void setPosition(sf::Vector2f pos);

    float getX() const { return x; }
    float getY() const { return y; }
    float getWidth() const { return szerokosc; }
    float getHeight() const { return wysokosc; }

};



