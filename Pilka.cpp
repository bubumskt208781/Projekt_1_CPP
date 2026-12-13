#include "Pilka.h"
#include <cmath>

Pilka::Pilka(float startX, float startY, float startVx, float startVy, float r)
    : x(startX), y(startY), vx(startVx), vy(startVy), radius(r)
{
    shape.setRadius(radius);
    shape.setOrigin({radius, radius});
    shape.setPosition({x, y});
    shape.setFillColor(sf::Color::Yellow);
}

void Pilka::move()
{
    x += vx;
    y += vy;
    shape.setPosition({x, y});
}

void Pilka::bounceX() 
{
   
    vx = -vx; 
    
}

void Pilka::bounceY() 
{

     vy = -vy;
    
}

void Pilka::collideWalls(float width)
{
    if (x - radius <= 0.f) {
        bounceX();
        x = radius;
        shape.setPosition({x, y});
    }
    else if (x + radius >= width) {
        bounceX();
        x = width - radius;
        shape.setPosition({x, y});
    }

    if (y - radius <= 0.f) {
        bounceY();
        y = radius;
        shape.setPosition({x, y});
    }
}

bool Pilka::collidePaddle(const Paletka& p)
{
    float palX = p.getX();
    float palY = p.getY();
    float palW = p.getWidth();
    float palH = p.getHeight();

    bool wZasieguX = (x >= palX - palW / 2.f) && (x <= palX + palW / 2.f);
    bool uderzaOdGory = ((y + radius) >= (palY - palH / 2.f)) && ((y - radius) < (palY - palH / 2.f));

    if (wZasieguX && uderzaOdGory) {
        vy = -std::abs(vy);
        y = (palY - palH / 2.f) - radius;
        shape.setPosition({x, y});
        return true;
    }
    return false;
}

void Pilka::draw(sf::RenderTarget& target) const
{
    target.draw(shape);
}

void Pilka::reset(sf::Vector2f pos, sf::Vector2f vel)
{
    x = pos.x;
    y = pos.y;
    vx = vel.x;
    vy = vel.y;
    shape.setPosition({x, y});
}