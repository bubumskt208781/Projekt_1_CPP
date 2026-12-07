#pragma once
#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>

#define MAX_LICZBA_POZIOMOW 4

class Menu
{
private:
    sf::Font font;
    std::vector<sf::Text> menu;
    int selectedItem = 0;

public:
    Menu(float width, float height)
    {
        if (!font.openFromFile("arial.ttf"))
        {
            std::cerr << "BLAD: Nie mozna wczytac czcionki arial.ttf!\n";
            return;
        }

        sf::Text t(font);

        // Indeks 0: Nowa gra
        t.setFillColor(sf::Color::Cyan);
        t.setStyle(sf::Text::Bold);
        t.setString("Nowa gra");
        t.setPosition(sf::Vector2f(width / 3.f, height / (MAX_LICZBA_POZIOMOW + 1) * 1.f));
        menu.push_back(t);

        // Indeks 1: Wczytaj gre
        t.setFillColor(sf::Color::White);
        t.setStyle(sf::Text::Regular);
        t.setString("Wczytaj gre");
        t.setPosition(sf::Vector2f(width / 3.f, height / (MAX_LICZBA_POZIOMOW + 1) * 2.f));
        menu.push_back(t);

        // Indeks 2: Ostatnie wyniki
        t.setFillColor(sf::Color::White);
        t.setStyle(sf::Text::Regular);
        t.setString("Ostatnie wyniki");
        t.setPosition(sf::Vector2f(width / 3.f, height / (MAX_LICZBA_POZIOMOW + 1) * 3.f));
        menu.push_back(t);

        // Indeks 3: Wyjscie
        t.setFillColor(sf::Color::White);
        t.setStyle(sf::Text::Regular);
        t.setString("Wyjscie");
        t.setPosition(sf::Vector2f(width / 3.f, height / (MAX_LICZBA_POZIOMOW + 1) * 4.f));
        menu.push_back(t);
    }

    ~Menu() = default;

    void przesunG()
    {
        if (menu.empty()) return;

        menu[selectedItem].setFillColor(sf::Color::White);
        menu[selectedItem].setStyle(sf::Text::Regular);
        selectedItem--;
        if (selectedItem < 0)
            selectedItem = static_cast<int>(menu.size()) - 1;
        menu[selectedItem].setFillColor(sf::Color::Cyan);
        menu[selectedItem].setStyle(sf::Text::Bold);
    }

    void przesunD()
    {
        if (menu.empty()) return;

        menu[selectedItem].setFillColor(sf::Color::White);
        menu[selectedItem].setStyle(sf::Text::Regular);
        selectedItem++;
        if (selectedItem >= static_cast<int>(menu.size()))
            selectedItem = 0;
        menu[selectedItem].setFillColor(sf::Color::Cyan);
        menu[selectedItem].setStyle(sf::Text::Bold);
    }

    int getSelectedItem() const { return selectedItem; }

    void draw(sf::RenderWindow& window) const
    {
        for (const auto& item : menu)
        {
            window.draw(item);
        }
    }
};