#pragma once
#include <SFML/Graphics.hpp>
#include "Paletka.h"

class Pilka {
private:
    float x, y;
    float vx, vy; //zmienione na px/s
    float radius;
    sf::CircleShape shape;

public:

    Pilka(float startX, float startY, float startVx, float startVy, float r);

    void move(float dt);
    void bounceX();
    void bounceY();
    void collideWalls(float width);
    bool collidePaddle(const Paletka& p);
    bool collideBlock(const sf::FloatRect& blockBounds);
    void draw(sf::RenderTarget& target) const;
    void reset(sf::Vector2f pos, sf::Vector2f vel);

    sf::FloatRect getBounds() const;
    
    float getX() const { return x; }
    float getY() const { return y; }
    float getVx() const { return vx; }
    float getVy() const { return vy; }
    float getRadius() const { return radius; }
};