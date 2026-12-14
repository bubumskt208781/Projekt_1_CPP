#include "catch_amalgamated.hpp"
#include "Config.h"
#include "Game.h"
#include "Stone.h"
#include <fstream>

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

TEST_CASE("Test Game: poprawnie zapisuje i wczytuje stan gry", "[game]") {

    Game game;

    SECTION("Stan startowy po utworzeniu obiektów"){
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
}


TEST_CASE("Test Config: poprawnie wczytuje ustawienia z pliku", "[config]") {

        const std::string testFile = "test_config_tmp.txt";

        // Zapisujemy tymczasowy plik konfiguracyjny
        {
                std::ofstream out(testFile);
                out << "# ten komentarz ma zostac pominiety\n";
                out << "BLOCK_COLS 8\n";
                out << "BLOCK_ROWS 4\n";
                out << "POINTS_PER_HIT 25\n";
        }

        REQUIRE(Config::loadFromFile(testFile));
        CHECK(Config::BLOCK_COLS == 8);
        CHECK(Config::BLOCK_ROWS == 4);
        CHECK(Config::POINTS_PER_HIT == 25);

        std::remove(testFile.c_str()); // sprzatanie po tescie
}


