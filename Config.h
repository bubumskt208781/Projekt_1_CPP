// plik utworozny w celu usunięcia wpisywania parametrów gry w 3 różnych miejscach, teraz wystarczy wczytać z pliku z jednego pliku i wczytać do wszystkich klas, które tego potrzebują

#pragma once

namespace Config {
    constexpr unsigned int WINDOW_WIDTH_PX = 800;
    constexpr unsigned int WINDOW_HEIGHT_PX = 600;
    constexpr float WINDOW_WIDTH = static_cast<float>(WINDOW_WIDTH_PX);
    constexpr float WINDOW_HEIGHT = static_cast<float>(WINDOW_HEIGHT_PX);
    constexpr unsigned int FPS_LIMIT = 60;
    constexpr float MAX_DT = 0.05f;

    // Paletka, zmiana sposobu obliczania prędkosci z px/klatke na px/sekunde, tak samo dla pilki
    constexpr float PADDLE_WIDTH = 100.f;
    constexpr float PADDLE_HEIGHT = 20.f;
    constexpr float PADDLE_START_X = WINDOW_WIDTH / 2.f;
    constexpr float PADDLE_START_Y = 560.f;
    constexpr float PADDLE_SPEED = 480.f;

    // Pilka
    constexpr float BALL_RADIUS = 8.f;
    constexpr float BALL_START_X = WINDOW_WIDTH / 2.f;
    constexpr float BALL_START_Y = 450.f;
    constexpr float BALL_START_VX = 240.f;
    constexpr float BALL_START_VY = -180.f;

    // Klocki
    constexpr int BLOCK_COLS = 6;
    constexpr int BLOCK_ROWS = 3;
    constexpr float BLOCK_GAP = 2.f;
    constexpr float BLOCK_TOP_OFFSET = 40.f;
    constexpr float BLOCK_HEIGHT = 20.f;
    constexpr float BLOCK_WIDTH = (WINDOW_WIDTH - (BLOCK_COLS - 1) * BLOCK_GAP) / BLOCK_COLS;

    // Punktacja
    constexpr int POINTS_PER_HIT = 10;
    constexpr int POINTS_PER_DESTROY = 20;

}