#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/Window/Event.hpp>
#include <iostream>
#include <cmath>
#include <optional>
#include "paletka.h"

class Pilka {
private:
    float x, y;
    float vx, vy;
    float radius;
    sf::CircleShape shape;

public:
    Pilka(float startX, float startY, float startVx, float startVy, float r) : x(startX), y(startY), vx(startVx), vy(startVy), radius(r)
    {
        shape.setRadius(radius);
        shape.setOrigin({radius, radius});
        shape.setPosition({x, y});
        shape.setFillColor(sf::Color::Yellow);
    }

    void move() {
        x += vx;
        y += vy;
        shape.setPosition({x, y});
    }

    void bounceX() { vx = -vx; }
    void bounceY() { vy = -vy; }

    void collideWalls(float width, float height) {
        // lewa ściana
        if (x - radius <= 0.0f) {
            bounceX();
            x = radius; 
            shape.setPosition({x, y});
        }
        // prawa ściana
        else if (x + radius >= width) {
            bounceX();
            x = width - radius;
            shape.setPosition({x, y});
        }

        //  sufit
        if (y - radius <= 0.0f) {
            bounceY();
            y = radius;
            shape.setPosition({x, y});
        }

    
    
    }

    bool collidePaddle(const Paletka& p) {
        float palX = p.getX();
        float palY = p.getY();
        float palW = p.getSzerokosc();
        float palH = p.getWysokosc();

        bool wZasieguX = (x >= palX - palW / 2.0f) && (x <= palX + palW / 2.0f);
        
  
        bool uderzaOdGory = ((y + radius) >= (palY - palH / 2.0f)) && ((y - radius) < (palY - palH / 2.0f));

        if (wZasieguX && uderzaOdGory) {
            vy = -std::abs(vy);
            y = (palY - palH / 2.0f) - radius;
            shape.setPosition({x, y});
            return true;
        }
        return false;
    }

    void draw(sf::RenderTarget& target) {
        target.draw(shape);
    }

    void reset(sf::Vector2f pos, sf::Vector2f vel) {
        x = pos.x;
        y = pos.y;
        vx = vel.x;
        vy = vel.y;
        shape.setPosition({x, y});
    }

    float getX() const { return x; }
    float getY() const { return y; }
    float getVx() const { return vx; }
    float getVy() const { return vy; }
    float getRadius() const { return radius; }
};