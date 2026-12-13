#include "Menu.h"
#include <array>
#include <iostream>
#include <string>

Menu::Menu(float width, float height)
{
    if (!font.openFromFile("arial.ttf")) {
        std::cerr << "BLAD: Nie mozna wczytac czcionki arial.ttf!\n";
        return;
    }

    const std::array<std::string, 4> opcje = {
        "Nowa gra",
        "Wczytaj gre",
        "Ostatnie wyniki",
        "Wyjscie"
    };

    const float odstep = height / static_cast<float>(opcje.size() + 1);

    for (std::size_t i = 0; i < opcje.size(); ++i) {
        sf::Text t(font);
        t.setString(opcje[i]);
        t.setPosition({width / 3.f, odstep * static_cast<float>(i + 1)});

        if (i == 0) {
            t.setFillColor(sf::Color::Cyan);
            t.setStyle(sf::Text::Bold);
        } else {
            t.setFillColor(sf::Color::White);
            t.setStyle(sf::Text::Regular);
        }

        menu.push_back(t);
    }
}

void Menu::przesunG()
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

void Menu::przesunD()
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

void Menu::draw(sf::RenderTarget& target) const
{
    for (const auto& item : menu) {
        target.draw(item);
    }
}