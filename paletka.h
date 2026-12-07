#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/Window/Event.hpp>
#include <iostream>
#include <cmath>
#include <optional>



class Paletka {

private:
    float x;
    float y;
    float szerokosc;
    float wysokosc;
    float predkosc;

    sf::RectangleShape shape;

public:
    Paletka(float startX, float startY, float startWIDTH, float startH, float startV): x(startX), y(startY), szerokosc(startWIDTH), wysokosc(startH), predkosc(startV){

        shape.setSize({szerokosc, wysokosc});
        shape.setOrigin({szerokosc / 2.0f, wysokosc / 2.0f});
        shape.setPosition({x, y});
        shape.setFillColor(sf::Color::Cyan);
    }

    void moveLeft(){

        x -= predkosc;
        shape.setPosition({x, y});

    }

    void moveRight(){

        x += predkosc;
        shape.setPosition({x, y});
    }

    void clampToBounds(float width){

        if (x - szerokosc / 2.0f < 0.0f) {
            x = szerokosc / 2.0f;
        }

        if (x + szerokosc / 2.0f > width) {
            x = width - szerokosc / 2.0f;
        }
        shape.setPosition({x, y});
    }
    
    void draw(sf::RenderTarget& target) {
        target.draw(shape);
    }

    void setPosition(sf::Vector2f pos) {
        x = pos.x;
        y = pos.y;
        shape.setPosition({x, y});
    }

    float getX() const { return x; }
    float getY() const { return y; }
    float getSzerokosc() const { return szerokosc; }
    float getWysokosc() const { return wysokosc; }

};