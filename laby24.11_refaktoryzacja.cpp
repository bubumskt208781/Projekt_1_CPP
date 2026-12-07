#include <SFML/Graphics.hpp>
#include <SFML/Window/Event.hpp>
#include <iostream>
#include <optional>
#include "Menu.h"
#include "Game.h"
#include "GameState.h"

enum class AppState { Menu, Playing, Scores, Exiting };

int main() {

sf::RenderWindow window(sf::VideoMode({800, 600}), "ARKANOID TEST 100 iles");
window.setFramerateLimit(60);

Menu menu(static_cast<float>(window.getSize().x), static_cast<float>(window.getSize().y));
Game game; // Zaladuje bloki, paletke itp.
AppState currentState = AppState::Menu;
sf::Clock deltaClock;


while (window.isOpen())
    {
        sf::Time dt = deltaClock.restart();

        // 1. Obsluga zdarzen
        while (const std::optional<sf::Event> event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                currentState = AppState::Exiting;
            }

            if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>())
            {
                if (currentState == AppState::Menu)
                {
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Up)
                    {
                        menu.przesunG();
                    }
                    else if (keyPressed->scancode == sf::Keyboard::Scancode::Down)
                    {
                        menu.przesunD();
                    }
                    else if (keyPressed->scancode == sf::Keyboard::Scancode::Enter)
                    {
                        if (menu.getSelectedItem() == 0) // Nowa gra
                        {
                            game.reset();
                            currentState = AppState::Playing;
                        }
                        else if (menu.getSelectedItem() == 1) // Wczytaj gre
                        {
                            GameState state;
                            if (state.loadFromFile("zapis.txt"))
                            {
                                state.apply(game.getPaletka(), game.getPilka(), game.getBloki());
                                game.clearGameOver(); // zeby po wczesniejszej przegranej nie wywalilo od razu do menu
                                currentState = AppState::Playing;
                                std::cout << "Gra wczytana!\n";
                            }
                            else
                            {
                                std::cout << "Blad: nie znaleziono pliku zapis.txt!\n";
                            }
                        }
                        else if (menu.getSelectedItem() == 2) // Ostatnie wyniki
                        {
                            std::cout << "Ostatnie wyniki (ESC - powrot do menu)\n";
                            currentState = AppState::Scores;
                        }
                        else if (menu.getSelectedItem() == 3) // Wyjscie
                        {
                            currentState = AppState::Exiting;
                        }
                    }
                }
                else if (currentState == AppState::Playing)
                {
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Escape)
                    {
                        currentState = AppState::Menu;
                    }
                    else if (keyPressed->scancode == sf::Keyboard::Scancode::F5)
                    {
                        GameState state;
                        state.capture(game.getPaletka(), game.getPilka(), game.getBloki());
                        if (state.saveToFile("zapis.txt"))
                        {
                            std::cout << "Gra zapisana!\n";
                        }
                        else
                        {
                            std::cout << "Blad zapisu!\n";
                        }
                    }
                }
                else if (currentState == AppState::Scores)
                {

                    if (keyPressed->scancode == sf::Keyboard::Scancode::Escape)
                    {
                        currentState = AppState::Menu;
                    }

                }
            }
        }

                switch (currentState)
        {
            case AppState::Menu:
                break;

            case AppState::Playing:
                game.update(dt);
                if (game.isGameOver())
                {
                    currentState = AppState::Menu;
                }

                

                break;

            case AppState::Scores:
                break;

            case AppState::Exiting:
                window.close();
                break;
        }

        window.clear();

        if (currentState == AppState::Menu)
        {
            menu.draw(window);
        }
        else if (currentState == AppState::Playing)
        {
            game.render(window);
        }

        window.display();
    }


    return 0;

}