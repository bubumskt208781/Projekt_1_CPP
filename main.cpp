#include <SFML/Graphics.hpp>
#include <iostream>
#include <optional>
#include "Config.h"
#include "Menu.h"
#include "Game.h"
#include "Hud.h"
#include "ScoreManager.h"
//usuwam #include "GameState.h", odbiera tylko naciśniecia klawiszy, reszte robi game.h i cpp

enum class AppState { Menu, Playing, GameOver, Victory, Scores, Exiting };

int main()
{
    sf::RenderWindow window(
        sf::VideoMode({Config::WINDOW_WIDTH_PX, Config::WINDOW_HEIGHT_PX}),
        "Arkanoid"
    );
    
    window.setFramerateLimit(Config::FPS_LIMIT);

    Menu menu(Config::WINDOW_WIDTH, Config::WINDOW_HEIGHT);
    Hud hud(Config::WINDOW_WIDTH, Config::WINDOW_HEIGHT);
    Game game;
    ScoreManager scoreManager(5);
    scoreManager.loadFromFile("wyniki.txt"); 
    AppState currentState = AppState::Menu;
    sf::Clock deltaClock;

    while (window.isOpen()) 
    {
        sf::Time dt = deltaClock.restart();

        while (const std::optional<sf::Event> event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                currentState = AppState::Exiting;
                window.close();
            }

            if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
                if (currentState == AppState::Menu) {
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Up) {
                        menu.przesunG();
                    }
                    else if (keyPressed->scancode == sf::Keyboard::Scancode::Down) {
                        menu.przesunD();
                    }
                    else if (keyPressed->scancode == sf::Keyboard::Scancode::Enter) {
                        if (menu.getSelectedItem() == 0) {
                            game.reset();
                            hud.setScore(game.getScore());
                            currentState = AppState::Playing;
                        }
                        else if (menu.getSelectedItem() == 1) {
                            
                            if (game.loadFromFile("zapis.txt")) {
                                hud.setScore(game.getScore());
                                currentState = AppState::Playing;
                                std::cout << "Gra wczytana!\n";
                            } else {
                                std::cout << "Blad: nie znaleziono pliku zapis.txt!\n";
                            }
                        }
                        else if (menu.getSelectedItem() == 2) {
                            hud.setScoresScreen(scoreManager.getScores());
                            currentState = AppState::Scores;
                        }
                        else if (menu.getSelectedItem() == 3) {
                            currentState = AppState::Exiting;
                        }
                    }
                }
                else if (currentState == AppState::Playing) {
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Escape) {
                        currentState = AppState::Menu;
                    }
                    else if (keyPressed->scancode == sf::Keyboard::Scancode::F5) {
                       
                        if (game.saveToFile("zapis.txt")) {
                            std::cout << "Gra zapisana!\n";
                        } else {
                            std::cout << "Blad zapisu!\n";
                        }
                    }
                }
                else if (currentState == AppState::GameOver || currentState == AppState::Victory) {
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Enter) {
                        game.reset();
                        hud.setScore(game.getScore());
                        currentState = AppState::Playing;
                    }
                    else if (keyPressed->scancode == sf::Keyboard::Scancode::Escape) {
                        currentState = AppState::Menu;
                    }
                }
                else if (currentState == AppState::Scores) {
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Escape) {
                        currentState = AppState::Menu;
                    }
                }
            }
        }

        switch (currentState) {
            case AppState::Menu:
                break;

            case AppState::Playing:
            {
                PaddleMove moveDir = PaddleMove::None;
                bool leftPressed = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) ||
                                   sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left);
                bool rightPressed = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) ||
                                    sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right);

                if (leftPressed && !rightPressed) {
                    moveDir = PaddleMove::Left;
                } else if (rightPressed && !leftPressed) {
                    moveDir = PaddleMove::Right;
                }

                game.update(dt.asSeconds(), moveDir);
                hud.setScore(game.getScore());

                if (game.isVictory()) {
                    scoreManager.addScore(game.getScore());
                    scoreManager.saveToFile("wyniki.txt");
                    hud.setEndScreen(true, game.getScore());
                    currentState = AppState::Victory;
                }
                else if (game.isGameOver()) {
                    scoreManager.addScore(game.getScore());
                    scoreManager.saveToFile("wyniki.txt");
                    hud.setEndScreen(false, game.getScore());
                    currentState = AppState::GameOver;
                }
                break;
            }   

            case AppState::GameOver:
                break;
            case AppState::Victory:
                break;
            case AppState::Scores:
                break;

            case AppState::Exiting:
                window.close();
                break;

        }

        if (!window.isOpen()) 
        {
            break;
        }

        window.clear();

        if (currentState == AppState::Menu) {
            menu.draw(window);
        }
        else if (currentState == AppState::Playing) {
            game.render(window);
            hud.drawGameplay(window);
        }
        else if (currentState == AppState::GameOver || currentState == AppState::Victory) {
            game.render(window);
            hud.drawEndScreen(window);
        }
        else if (currentState == AppState::Scores) {
            hud.drawScoresScreen(window);
        }

        window.display();
    }

    return 0;
}