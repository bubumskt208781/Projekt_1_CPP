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

void Pilka::move(float dt)
{
    x += vx*dt;
    y += vy*dt;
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
        vx = std::abs(vx); // zawsze odbijana w prawo
        x = radius;
        shape.setPosition({x, y});
    }
    else if (x + radius >= width) {
        vx = -std::abs(vx); // zawsze odbijana w lewo, minus przed abs
        x = width - radius;
        shape.setPosition({x, y});
    }

    if (y - radius <= 0.f) {
        vy = std::abs(vy); // zawsze odbijana w dol
        y = radius;
        shape.setPosition({x, y});
    }
}

bool Pilka::collidePaddle(const Paletka& p)
{
    if (vy <= 0.f) {
        return false; // odbijana tylko, gdy pilka leci w dol
    }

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

bool Pilka::collideBlock(const sf::FloatRect& blockBounds)
{
    auto intersection = getBounds().findIntersection(blockBounds);
    if (!intersection.has_value()) {
        return false;
    }

    float overlapX = intersection->size.x;
    float overlapY = intersection->size.y;

    if (overlapX < overlapY) 
    {

        bounceX();
        float blockCenterX = blockBounds.position.x + blockBounds.size.x / 2.f;
        if (x < blockCenterX) {
            x -= overlapX;
        } else {
            x += overlapX;
        }
    }
    else 
    {

        bounceY();
        float blockCenterY = blockBounds.position.y + blockBounds.size.y / 2.f;
        if (y < blockCenterY) {
            y -= overlapY;
        } else {
            y += overlapY;
        }
    }

    shape.setPosition({x, y});
    return true;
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

sf::FloatRect Pilka::getBounds() const
{
    return sf::FloatRect(
        {x - radius, y - radius},
        {radius * 2.f, radius * 2.f}
    );
}