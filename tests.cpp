#include "catch_amalgamated.hpp"
#include "Config.h"
#include "Game.h"
#include "Stone.h"
#include "ScoreManager.h"
#include <fstream>
#include <cstdio>

//STONE - testy

TEST_CASE("Test Stone: poprawnie obsluguje HP i flage zniszczenia", "[stone]"){

        Stone blok({100.f, 100.f}, {50.f, 20.f}, 2);

        REQUIRE(blok.getHP() == 2);
        REQUIRE_FALSE(blok.isDestroyed());

        SECTION("Pojedyncze trafienie zmniejsza HP, nie niszczy klocka") {

            blok.trafienie();
            REQUIRE(blok.getHP() == 1);
            REQUIRE_FALSE(blok.isDestroyed());
        }

        SECTION("Dwa trafienia niszcza klocek") {

            blok.trafienie();
            blok.trafienie();
            REQUIRE(blok.getHP() == 0);
            REQUIRE(blok.isDestroyed());
        }

        SECTION("Trafienie po zniszczeniu nie zmienia HP na ujemne") {

            blok.trafienie();
            blok.trafienie();
            blok.trafienie(); // dodatkowe trafienie po zniszczeniu, czy nie wrzuci ujemnego HP
            REQUIRE(blok.getHP() == 0);
            REQUIRE(blok.isDestroyed());
        }
}

//PALETKA - testy

TEST_CASE("Test paletki, czy zachowuje predkosc, test blokad lewej i prawej krawedzi", "[paletka]") {

        SECTION("Ruch w lewo nie wychodzi poza lewa krawedz") {
            Paletka paletka(Config::PADDLE_WIDTH / 2.f, Config::PADDLE_START_Y,
                            Config::PADDLE_WIDTH, Config::PADDLE_HEIGHT, Config::PADDLE_SPEED);
            paletka.moveLeft(0.1f);
            paletka.clampToBounds(Config::WINDOW_WIDTH);
            REQUIRE(paletka.getX() == Catch::Approx(Config::PADDLE_WIDTH / 2.f).margin(0.01f));
        }

        SECTION("Ruch w prawo nie wychodzi poza prawa krawedz") {
            Paletka paletka(Config::WINDOW_WIDTH - Config::PADDLE_WIDTH / 2.f, Config::PADDLE_START_Y,
                            Config::PADDLE_WIDTH, Config::PADDLE_HEIGHT, Config::PADDLE_SPEED);
            paletka.moveRight(0.1f);
            paletka.clampToBounds(Config::WINDOW_WIDTH);
            REQUIRE(paletka.getX() == Catch::Approx(Config::WINDOW_WIDTH - Config::PADDLE_WIDTH / 2.f).margin(0.01f));
        }

        SECTION("Ruch w prawo i w lewo zgadza sie ze wzorem s = v * dt") {
            Paletka paletka(Config::PADDLE_START_X, Config::PADDLE_START_Y,
                            Config::PADDLE_WIDTH, Config::PADDLE_HEIGHT, Config::PADDLE_SPEED);
            float startX = paletka.getX();
            float dt = 0.02f;

            paletka.moveRight(dt);
            REQUIRE(paletka.getX() == Catch::Approx(startX + Config::PADDLE_SPEED * dt).margin(0.01f));

            paletka.moveLeft(dt);
            REQUIRE(paletka.getX() == Catch::Approx(startX).margin(0.01f));
        }
}

//PILKA - testy

TEST_CASE("Test pilki, czy poprawnie obsluguje ruch i kolizje z scianami, paletka, klockiem", "[pilka]") {

        SECTION("Ruch pilki zgodny z predkoscia i czasem dt") {

            Pilka pilka(Config::BALL_START_X, Config::BALL_START_Y, Config::BALL_START_VX, Config::BALL_START_VY, Config::BALL_RADIUS);
            float startX = pilka.getX();
            float startY = pilka.getY();
            float dt = 0.02f; 

            pilka.move(dt);

            float oczekiwaneX = startX + pilka.getVx() * dt;
            float oczekiwaneY = startY + pilka.getVy() * dt;

            REQUIRE(pilka.getX() == Catch::Approx(oczekiwaneX).margin(0.01f));
            REQUIRE(pilka.getY() == Catch::Approx(oczekiwaneY).margin(0.01f));
        }

        SECTION("Kolizja z lewa sciana odbija pilke w prawo") {
            Pilka pilka(Config::BALL_RADIUS - 2.f, 300.f, -200.f, 0.f, Config::BALL_RADIUS);

            pilka.collideWalls(Config::WINDOW_WIDTH);

            REQUIRE(pilka.getVx() > 0.f);
        }

        SECTION("Kolizja z prawa sciana odbija pilke w lewo") {
            Pilka pilka(Config::WINDOW_WIDTH - Config::BALL_RADIUS + 2.f, 300.f, 200.f, 0.f, Config::BALL_RADIUS);
            pilka.collideWalls(Config::WINDOW_WIDTH);
            REQUIRE(pilka.getVx() < 0.f);
        }

        SECTION("Kolizja z gorna sciana odbija pilke w dol") {
        
            Pilka pilka(400.f, Config::BALL_RADIUS - 2.f, 0.f, -200.f, Config::BALL_RADIUS);

            pilka.collideWalls(Config::WINDOW_WIDTH);

            REQUIRE(pilka.getVy() > 0.f);
        }

        SECTION("Kolizja z paletka odbija pilke w gore, bez zmiany kierunku w poziomie") {

            Paletka paletka(Config::PADDLE_START_X, Config::PADDLE_START_Y, Config::PADDLE_WIDTH, Config::PADDLE_HEIGHT, Config::PADDLE_SPEED);

            float ballX = paletka.getX();
            float ballY = paletka.getY() - Config::PADDLE_HEIGHT / 2.f - Config::BALL_RADIUS + 1.f;
            float startVx = 100.f;
            Pilka pilka(ballX, ballY, startVx, 100.f, Config::BALL_RADIUS);

            bool collided = pilka.collidePaddle(paletka);
            REQUIRE(collided);
            REQUIRE(pilka.getVy() < 0.f); // odbicie w gore
            REQUIRE(pilka.getVx() == Catch::Approx(startVx).margin(0.01f)); // brak zmiany kierunku w poziomie
        }

        SECTION("Kolizja z klockiem od dolu odbija pilke w dol (zmienia tylko vy)") {
            Stone blok({100.f, 100.f}, {50.f, 20.f}, 2);
            sf::FloatRect b = blok.getGlobalBounds();

            // Srodek klocka w X, lekkie nachodzenie od spodu w Y, pilka leci w gore
            float ballX = b.position.x + b.size.x / 2.f;
            float ballY = b.position.y + b.size.y + Config::BALL_RADIUS - 2.f;
            float startVx = 120.f;
            Pilka pilka(ballX, ballY, startVx, -200.f, Config::BALL_RADIUS);

            bool collided = pilka.collideBlock(b);

            REQUIRE(collided);
            REQUIRE(pilka.getVy() > 0.f);
            REQUIRE(pilka.getVx() == Catch::Approx(startVx).margin(0.01f));
        }

        SECTION("Kolizja z klockiem z lewego boku odbija pilke w lewo (zmienia tylko vx)") {
            Stone blok({100.f, 100.f}, {50.f, 20.f}, 2);
            sf::FloatRect b = blok.getGlobalBounds();

            // Lekkie nachodzenie z lewej w X, srodek klocka w Y, pilka leci w prawo
            float ballX = b.position.x - Config::BALL_RADIUS + 2.f;
            float ballY = b.position.y + b.size.y / 2.f;
            float startVy = -150.f;
            Pilka pilka(ballX, ballY, 200.f, startVy, Config::BALL_RADIUS);

            bool collided = pilka.collideBlock(b);

            REQUIRE(collided);
            REQUIRE(pilka.getVx() < 0.f);
            REQUIRE(pilka.getVy() == Catch::Approx(startVy).margin(0.01f));
        }

        SECTION("Brak kontaktu z klockiem zwraca false i nie zmienia predkosci") {
            Stone blok({100.f, 100.f}, {50.f, 20.f}, 2);
            sf::FloatRect b = blok.getGlobalBounds();
            Pilka pilka(400.f, 400.f, 150.f, -150.f, Config::BALL_RADIUS);

            REQUIRE_FALSE(pilka.collideBlock(b));
            CHECK(pilka.getVx() == Catch::Approx(150.f).margin(0.01f));
            CHECK(pilka.getVy() == Catch::Approx(-150.f).margin(0.01f));
        }
}

//SCORE MANAGER - testy

TEST_CASE("Test ScoreManager: poprawne dodawanie i sortowanie wynikow, pokazuje maksymalnie 5, zapis, odczyt, brak pliku", "[scoremanager]") {

        SECTION("Dodawanie wynikow i sortowanie, brak ujemnych i maksymalnie 5 wynikow") {

            ScoreManager sm(5);
            sm.addScore(100);
            sm.addScore(200);
            sm.addScore(-400);
            sm.addScore(150);
            sm.addScore(50);
            sm.addScore(300);
            sm.addScore(250); // powinno usunac najnizszy wynik i wynik ujemny

            const auto& scores = sm.getScores();
            REQUIRE(scores.size() == 5);
            REQUIRE(scores[0] == 300);
            REQUIRE(scores[1] == 250);
            REQUIRE(scores[2] == 200);
            REQUIRE(scores[3] == 150);
            REQUIRE(scores[4] == 100);
        }

        SECTION("Test zapisu i odczytu z pliku") {
            const std::string testFile = "test_wyniki_tmp.txt";

            ScoreManager smZapis(5);
            smZapis.addScore(200);
            smZapis.addScore(400);
            smZapis.addScore(300);
            REQUIRE(smZapis.saveToFile(testFile));

            ScoreManager smOdczyt(5);
            REQUIRE(smOdczyt.loadFromFile(testFile));
            REQUIRE(smOdczyt.getScores().size() == 3);
            CHECK(smOdczyt.getScores()[0] == 400);
            CHECK(smOdczyt.getScores()[1] == 300);
            CHECK(smOdczyt.getScores()[2] == 200);

            std::remove(testFile.c_str());
        }

        SECTION("Test odczytu z nieistniejacego pliku") {
            ScoreManager sm(5);
            REQUIRE_FALSE(sm.loadFromFile("nieistniejacy_plik.txt"));
        }
}


//GAME - testy

TEST_CASE("Test Game: stan startowy, fizyka, MAX_DT, przegrana i reset", "[game]") {

    Game game;

    SECTION("Stan startowy po utworzeniu obiektow"){
        CHECK_FALSE(game.isGameOver());
        CHECK_FALSE(game.isVictory());
        CHECK(game.getScore() == 0);
        CHECK(game.getBlockCount() == static_cast<std::size_t>(Config::BLOCK_COLS * Config::BLOCK_ROWS));
    }

    SECTION("Ruch paletki jest zgodny z nowym wzorek s=v*dt"){

        float startX = game.getPaletka().getX();
        float dt = 0.02f; 

        game.update(dt, PaddleMove::Right);

        float oczekiwaneX = startX + Config::PADDLE_SPEED * dt;
        REQUIRE(game.getPaletka().getX() == Catch::Approx(oczekiwaneX).margin(0.01f));
    }

    SECTION("Game::update ogranicza zbyt duze dt do Config::MAX_DT") {
        float startX = game.getPaletka().getX();
        float dt = 0.1f; // powyzej MAX_DT (0.05f)

        game.update(dt, PaddleMove::Right);

        float oczekiwaneX = startX + Config::PADDLE_SPEED * Config::MAX_DT;
        REQUIRE(game.getPaletka().getX() == Catch::Approx(oczekiwaneX).margin(0.01f));
    }

    SECTION("Sprawdzanie warunku przegranej i poprawnego resetu gry") {

        for (int i = 0; i < 2000 && !game.isGameOver(); ++i) {
        game.update(0.02f, PaddleMove::Left);
        }
        REQUIRE(game.isGameOver());
        REQUIRE_FALSE(game.isVictory());

  
        game.reset();
        REQUIRE_FALSE(game.isGameOver());
        REQUIRE_FALSE(game.isVictory());
        CHECK(game.getScore() == 0);
        CHECK(game.getBlockCount() == static_cast<std::size_t>(Config::BLOCK_COLS * Config::BLOCK_ROWS));
    }
}

// GAMESTATE - testy

TEST_CASE("Test GameState: zapis i wczytywanie stanu gry", "[state]") {

    SECTION("Zapis i odczyt odtwarza pozycje paletki, pilki, wynik i liczbe klockow") {
        const std::string testFile = "test_zapis_tmp.txt";

        Game gameZapis;
        // Symulujemy kilka klatek, zeby paletka i pilka odeszly od pozycji startowej
        for (int i = 0; i < 5; ++i) {
            gameZapis.update(0.02f, PaddleMove::Right);
        }

        float savedPaddleX = gameZapis.getPaletka().getX();
        float savedBallX = gameZapis.getPilka().getX();
        float savedBallY = gameZapis.getPilka().getY();
        int savedScore = gameZapis.getScore();
        std::size_t savedBlocks = gameZapis.getBlockCount();

        REQUIRE(gameZapis.saveToFile(testFile));

        Game gameOdczyt;
        REQUIRE(gameOdczyt.loadFromFile(testFile));

        CHECK(gameOdczyt.getPaletka().getX() == Catch::Approx(savedPaddleX).margin(0.01f));
        CHECK(gameOdczyt.getPilka().getX() == Catch::Approx(savedBallX).margin(0.01f));
        CHECK(gameOdczyt.getPilka().getY() == Catch::Approx(savedBallY).margin(0.01f));
        CHECK(gameOdczyt.getScore() == savedScore);
        CHECK(gameOdczyt.getBlockCount() == savedBlocks);

        std::remove(testFile.c_str());
    }

    SECTION("Wczytanie nieistniejacego pliku zwraca false i nie psuje stanu gry") {
        Game game;
        std::size_t blocksBefore = game.getBlockCount();

        REQUIRE_FALSE(game.loadFromFile("nieistniejacy_zapis.txt"));
        CHECK(game.getBlockCount() == blocksBefore);
    }
}

// CONFIG - testy

static void resetConfigToDefaults() {
    Config::WINDOW_WIDTH_PX = 800;
    Config::WINDOW_HEIGHT_PX = 600;
    Config::WINDOW_WIDTH = 800.f;
    Config::WINDOW_HEIGHT = 600.f;
    Config::FPS_LIMIT = 60;
    Config::MAX_DT = 0.05f;
    Config::PADDLE_WIDTH = 100.f;
    Config::PADDLE_START_X = Config::WINDOW_WIDTH / 2.f;
    Config::BALL_START_X = Config::WINDOW_WIDTH / 2.f;
    Config::BLOCK_COLS = 6;
    Config::BLOCK_ROWS = 3;
    Config::BLOCK_GAP = 2.f;
    Config::BLOCK_WIDTH = (Config::WINDOW_WIDTH - (Config::BLOCK_COLS - 1) * Config::BLOCK_GAP) / Config::BLOCK_COLS;
    Config::POINTS_PER_HIT = 10;
    Config::POINTS_PER_DESTROY = 20;
}

TEST_CASE("Test Config: wczytywanie, pochodne, zabezpieczenia i brak pliku", "[config]") {
    const std::string testFile = "test_config_tmp.txt";

    SECTION("Poprawnie wczytuje ustawienia, pomija komentarze i przelicza wartosci pochodne") {
        {
            std::ofstream out(testFile);
            out << "# ten komentarz ma zostac pominiety\n";
            out << "WINDOW_WIDTH_PX 1000\n";
            out << "BLOCK_COLS 8\n";
            out << "BLOCK_ROWS 4\n";
            out << "POINTS_PER_HIT 25\n";
        }

        REQUIRE(Config::loadFromFile(testFile));
        CHECK(Config::WINDOW_WIDTH_PX == 1000);
        CHECK(Config::WINDOW_WIDTH == Catch::Approx(1000.f).margin(0.01f));
        CHECK(Config::PADDLE_START_X == Catch::Approx(500.f).margin(0.01f));
        CHECK(Config::BALL_START_X == Catch::Approx(500.f).margin(0.01f));
        CHECK(Config::BLOCK_COLS == 8);
        CHECK(Config::BLOCK_ROWS == 4);
        CHECK(Config::POINTS_PER_HIT == 25);

        float expectedBlockWidth = (1000.f - 7.f * Config::BLOCK_GAP) / 8.f;
        CHECK(Config::BLOCK_WIDTH == Catch::Approx(expectedBlockWidth).margin(0.01f));

        std::remove(testFile.c_str());
    }

    SECTION("Bledne wartosci w pliku zostaja cofniete do bezpiecznych domyslnych") {
        {
            std::ofstream out(testFile);
            out << "WINDOW_WIDTH_PX 50\n";
            out << "FPS_LIMIT 0\n";
            out << "MAX_DT -1.0\n";
            out << "BLOCK_COLS -3\n";
        }

        REQUIRE(Config::loadFromFile(testFile));
        CHECK(Config::WINDOW_WIDTH_PX == 800);
        CHECK(Config::FPS_LIMIT == 60);
        CHECK(Config::MAX_DT == Catch::Approx(0.05f).margin(0.001f));
        CHECK(Config::BLOCK_COLS == 6);

        std::remove(testFile.c_str());
    }

    SECTION("Brak pliku konfiguracyjnego zwraca false") {
        REQUIRE_FALSE(Config::loadFromFile("nieistniejacy_config.txt"));
    }

    // Przywracamy domyslne pola po kazdej sekcji, zeby nie zaburzyc innych testow
    resetConfigToDefaults();
}


