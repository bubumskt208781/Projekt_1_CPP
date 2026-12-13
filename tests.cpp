#include <cmath>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

#include "Config.h"
#include "Game.h"
#include "GameState.h"
#include "Paletka.h"
#include "Pilka.h"
#include "ScoreManager.h"
#include "Stone.h"


int testyZdane = 0;
int testyNiezdane = 0;

void sprawdz(bool warunek, const std::string& opis)
{
    if (warunek) {
        std::cout << "  [PASS] " << opis << "\n";
        testyZdane++;
    } else {
        std::cout << "  [FAIL] " << opis << "\n";
        testyNiezdane++;
    }
}

bool prawieRowne(float a, float b, float eps = 0.01f)
{
    return std::fabs(a - b) < eps;
}


// Testy klasy Paletka

void testPaletka()
{
    std::cout << "\n--- TESTY: Paletka ---\n";

    // Ruch z zaleznoscia od czasu dt (s = v * dt)
    Paletka p(400.f, 560.f, 100.f, 20.f, 200.f);
    p.moveRight(0.5f); // 200 px/s * 0.5 s = +100 px
    sprawdz(prawieRowne(p.getX(), 500.f), "moveRight przesuwa paletke o v * dt");

    p.moveLeft(0.25f); // -50 px -> 450
    sprawdz(prawieRowne(p.getX(), 450.f), "moveLeft przesuwa paletke o -v * dt");

    // Przypadki brzegowe: blokada na lewej i prawej krawedzi
    p.setPosition({-100.f, 560.f});
    p.clampToBounds(800.f);
    sprawdz(prawieRowne(p.getX(), 50.f), "clampToBounds zatrzymuje na lewej krawedzi (szerokosc / 2)");

    p.setPosition({950.f, 560.f});
    p.clampToBounds(800.f);
    sprawdz(prawieRowne(p.getX(), 750.f), "clampToBounds zatrzymuje na prawej krawedzi (width - szerokosc / 2)");
}


// Testy klasy Pilka

void testPilka()
{
    std::cout << "\n--- TESTY: Pilka ---\n";

    // Ruch s = v * dt
    Pilka b(100.f, 200.f, 200.f, -100.f, 8.f);
    b.move(0.5f);
    sprawdz(prawieRowne(b.getX(), 200.f) && prawieRowne(b.getY(), 150.f),
            "move(dt) przesuwa pilke zgodnie z wektorem predkosci");

    // Odbicia od scian i sufitu
    b.reset({5.f, 200.f}, {-200.f, 100.f});
    b.collideWalls(800.f);
    sprawdz(b.getVx() > 0.f && prawieRowne(b.getX(), 8.f),
            "collideWalls odbija od lewej sciany i koryguje pozycje");

    b.reset({798.f, 200.f}, {200.f, 100.f});
    b.collideWalls(800.f);
    sprawdz(b.getVx() < 0.f && prawieRowne(b.getX(), 792.f),
            "collideWalls odbija od prawej sciany i koryguje pozycje");

    b.reset({400.f, 3.f}, {100.f, -150.f});
    b.collideWalls(800.f);
    sprawdz(b.getVy() > 0.f && prawieRowne(b.getY(), 8.f),
            "collideWalls odbija od sufitu");

    // Odbicie od paletki: tylko gdy pilka spada w dol
    Paletka pal(400.f, 560.f, 100.f, 20.f, 480.f);
    b.reset({400.f, 545.f}, {0.f, 200.f});
    bool trafila = b.collidePaddle(pal);
    sprawdz(trafila && b.getVy() < 0.f,
            "collidePaddle odbija pilke spadajaca z gory");

    b.reset({400.f, 545.f}, {0.f, -200.f});
    sprawdz(!b.collidePaddle(pal),
            "collidePaddle ignoruje pilke lecaca w gore");

    // Kolizja z klockiem: od dolu vs z boku
    sf::FloatRect blok({100.f, 100.f}, {100.f, 40.f});

    b.reset({150.f, 145.f}, {100.f, -100.f});
    bool kolizjaDol = b.collideBlock(blok);
    sprawdz(kolizjaDol && b.getVy() > 0.f && b.getVx() > 0.f,
            "collideBlock od dolu odbija w osi Y (bez zmiany X)");

    b.reset({95.f, 120.f}, {100.f, 50.f});
    bool kolizjaBok = b.collideBlock(blok);
    sprawdz(kolizjaBok && b.getVx() < 0.f && b.getVy() > 0.f,
            "collideBlock z boku odbija w osi X (bez zmiany Y)");
}


// 3. Testy klasy Stone

void testStone()
{
    std::cout << "\n--- TESTY: Stone ---\n";

    Stone s({0.f, 0.f}, {100.f, 20.f}, 3);
    sprawdz(s.getHP() == 3 && !s.isDestroyed(), "Nowy klocek ma 3 HP i nie jest zniszczony");

    s.trafienie();
    sprawdz(s.getHP() == 2 && !s.isDestroyed(), "Po 1. trafieniu ma 2 HP");

    s.trafienie();
    sprawdz(s.getHP() == 1 && !s.isDestroyed(), "Po 2. trafieniu ma 1 HP");

    s.trafienie();
    sprawdz(s.getHP() == 0 && s.isDestroyed(), "Po 3. trafieniu ma 0 HP i jest zniszczony");

    s.trafienie();
    sprawdz(s.getHP() == 0 && s.isDestroyed(), "Kolejne trafienie nie daje ujemnego HP");

    // Przypadek brzegowy: ujemne startowe HP
    Stone pusty({0.f, 0.f}, {100.f, 20.f}, -5);
    sprawdz(pusty.getHP() == 0 && pusty.isDestroyed(), "Klocek z HP <= 0 jest od razu zniszczony");
}


// 4. Testy klasy ScoreManager

void testScoreManager()
{
    std::cout << "\n--- TESTY: ScoreManager ---\n";

    ScoreManager sm(3); // limit TOP 3
    sm.addScore(100);
    sm.addScore(500);
    sm.addScore(250);
    sm.addScore(400);
    sm.addScore(-50); // ujemny powinien zostac odrzucony

    const auto& wyniki = sm.getScores();
    sprawdz(wyniki.size() == 3, "Limit wynikow przycina liste do maxScores (3)");
    sprawdz(wyniki.size() == 3 && wyniki[0] == 500 && wyniki[1] == 400 && wyniki[2] == 250,
            "Wyniki sa posortowane malejaco i ujemny zostal odrzucony");

    // Zapis i odczyt z pliku tymczasowego
    const std::string plik = "test_wyniki_tmp.txt";
    sprawdz(sm.saveToFile(plik), "saveToFile zapisuje wyniki do pliku");

    ScoreManager sm2(3);
    sprawdz(sm2.loadFromFile(plik), "loadFromFile wczytuje zapisane wyniki");
    sprawdz(sm2.getScores() == sm.getScores(), "Wczytane wyniki sa identyczne z zapisanymi");

    // Obsluga bledu: brak pliku
    sprawdz(!sm2.loadFromFile("nieistniejacy_plik_12345.txt"),
            "loadFromFile zwraca false dla nieistniejacego pliku");

    std::remove(plik.c_str()); // sprzatamy plik tymczasowy
}


// 5. Testy klasy GameState zapis / odczyt stanu

void testGameState()
{
    std::cout << "\n--- TESTY: GameState ---\n";

    Paletka p1(320.f, 560.f, 100.f, 20.f, 480.f);
    Pilka b1(250.f, 300.f, -240.f, 180.f, 8.f);
    std::vector<Stone> bloki1;
    bloki1.emplace_back(sf::Vector2f(10.f, 50.f), sf::Vector2f(100.f, 20.f), 2);
    bloki1.emplace_back(sf::Vector2f(120.f, 50.f), sf::Vector2f(100.f, 20.f), 1);
    bloki1[1].trafienie(); // drugi klocek zniszczony - nie powinien sie zapisac

    const std::string plik = "test_zapis_tmp.txt";
    GameState stanZapis;
    stanZapis.capture(p1, b1, bloki1, 340);
    sprawdz(stanZapis.saveToFile(plik), "saveToFile zapisuje stan gry");

    GameState stanOdczyt;
    sprawdz(stanOdczyt.loadFromFile(plik), "loadFromFile wczytuje stan gry");

    Paletka p2(0.f, 0.f, 100.f, 20.f, 480.f);
    Pilka b2(0.f, 0.f, 0.f, 0.f, 8.f);
    std::vector<Stone> bloki2;
    int wynik2 = 0;
    stanOdczyt.apply(p2, b2, bloki2, wynik2);

    sprawdz(wynik2 == 340, "Odtworzony wynik jest poprawny");
    sprawdz(prawieRowne(p2.getX(), 320.f) && prawieRowne(p2.getY(), 560.f),
            "Odtworzona pozycja paletki jest poprawna");
    sprawdz(prawieRowne(b2.getX(), 250.f) && prawieRowne(b2.getVx(), -240.f),
            "Odtworzona pozycja i predkosc pilki sa poprawne");
    sprawdz(bloki2.size() == 1 && bloki2[0].getHP() == 2,
            "Zapisano tylko niezniszczone klocki z poprawnym HP");

    sprawdz(!stanOdczyt.loadFromFile("brak_takiego_pliku.txt"),
            "loadFromFile zwraca false dla nieistniejacego pliku");

    std::remove(plik.c_str());
}

// 6. Testy integracyjne klasy Game (bez okna i klawiatury)

void testGame()
{
    std::cout << "\n--- TESTY: Game ---\n";

    Game game;
    const std::size_t oczekiwaneBloki = static_cast<std::size_t>(Config::BLOCK_COLS * Config::BLOCK_ROWS);
    sprawdz(game.getBlockCount() == oczekiwaneBloki && game.getScore() == 0,
            "Nowa gra ma pelna liczbe blokow i 0 punktow");
    sprawdz(!game.isGameOver() && !game.isVictory(),
            "Nowa gra nie jest od razu zakonczona");

    // Symulacja sterowania paletka w lewo bez klawiatury
    float startX = game.getPaletka().getX();
    game.update(0.05f, PaddleMove::Left);
    sprawdz(game.getPaletka().getX() < startX,
            "Game::update(dt, PaddleMove::Left) przesuwa paletke w lewo");

    // Test wygranej i naliczania punktow po zbiciu ostatniego klocka
    const std::string plikWygrana = "test_wygrana_tmp.txt";
    {
        std::ofstream f(plikWygrana);
        f << "SCORE 0\n";
        f << "PADDLE 400 560\n";
        f << "BALL 400 232 0 -200\n"; // leci prosto w gore w klocek ponizej
        f << "BLOCKS_COUNT 1\n";
        f << "350 200 1\n";           // ostatni klocek (1 HP)
    }
    sprawdz(game.loadFromFile(plikWygrana), "Wczytano scenariusz testowy wygranej");
    game.update(0.03f, PaddleMove::None); // pilka uderza w klocek i go niszczy
    sprawdz(game.getBlockCount() == 0, "Zniszczony klocek zostal usuniety z wektora");
    sprawdz(game.getScore() == Config::POINTS_PER_HIT + Config::POINTS_PER_DESTROY,
            "Naliczono punkty za trafienie i zniszczenie klocka");
    sprawdz(game.isVictory(), "Po zbiciu ostatniego klocka gra ustawia isVictory()");
    std::remove(plikWygrana.c_str());

    // Test przegranej po spadnieciu pilki ponizej dolnej krawedzi
    const std::string plikPrzegrana = "test_przegrana_tmp.txt";
    {
        std::ofstream f(plikPrzegrana);
        f << "SCORE 50\n";
        f << "PADDLE 100 560\n";
        f << "BALL 400 602 0 200\n"; // spada poza dol okna (HEIGHT = 600)
        f << "BLOCKS_COUNT 1\n";
        f << "100 100 1\n";
    }
    sprawdz(game.loadFromFile(plikPrzegrana), "Wczytano scenariusz testowy przegranej");
    game.update(0.05f, PaddleMove::None);
    sprawdz(game.isGameOver(), "Po wypadnieciu pilki poza dol ekranu gra ustawia isGameOver()");
    std::remove(plikPrzegrana.c_str());
}


// Punkt startowy testow (obsluguje tez selektywne uruchamianie)

int main(int argc, char* argv[])
{
    std::string wybrany = (argc > 1) ? argv[1] : "all";

    std::cout << "  TESTY AUTOMATYCZNE ARKANOID (" << wybrany << ")\n";

    if (wybrany == "all" || wybrany == "paletka") testPaletka();
    if (wybrany == "all" || wybrany == "pilka")   testPilka();
    if (wybrany == "all" || wybrany == "stone")   testStone();
    if (wybrany == "all" || wybrany == "scores")  testScoreManager();
    if (wybrany == "all" || wybrany == "state")   testGameState();
    if (wybrany == "all" || wybrany == "game")    testGame();

    if (testyZdane == 0 && testyNiezdane == 0) {
        std::cout << "Nieznany zestaw testow: " << wybrany << "\n";
        std::cout << "Dostepne: all, paletka, pilka, stone, scores, state, game\n";
        return 1;
    }

    std::cout << "\n\n\n  PODSUMOWANIE: " << testyZdane << " zdanych, "
              << testyNiezdane << " niezdanych\n";


    return (testyNiezdane == 0) ? 0 : 1;
}