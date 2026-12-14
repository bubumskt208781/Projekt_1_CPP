#pragma once
#include <string>

namespace Config {
    inline unsigned int WINDOW_WIDTH_PX = 800;
    inline unsigned int WINDOW_HEIGHT_PX = 600;
    inline float WINDOW_WIDTH = static_cast<float>(WINDOW_WIDTH_PX);
    inline float WINDOW_HEIGHT = static_cast<float>(WINDOW_HEIGHT_PX);
    inline unsigned int FPS_LIMIT = 60;
    inline float MAX_DT = 0.05f;

    // Paletka, zmiana sposobu obliczania prędkosci z px/klatke na px/sekunde, tak samo dla pilki
    inline float PADDLE_WIDTH = 100.f;
    inline float PADDLE_HEIGHT = 20.f;
    inline float PADDLE_START_X = WINDOW_WIDTH / 2.f;
    inline float PADDLE_START_Y = 560.f;
    inline float PADDLE_SPEED = 480.f;

    // Pilka
    inline float BALL_RADIUS = 8.f;
    inline float BALL_START_X = WINDOW_WIDTH / 2.f;
    inline float BALL_START_Y = 450.f;
    inline float BALL_START_VX = 240.f;
    inline float BALL_START_VY = -180.f;

    // Klocki
    inline int BLOCK_COLS = 6;
    inline int BLOCK_ROWS = 3;
    inline float BLOCK_GAP = 2.f;
    inline float BLOCK_TOP_OFFSET = 40.f;
    inline float BLOCK_HEIGHT = 20.f;
    inline float BLOCK_WIDTH = (WINDOW_WIDTH - (BLOCK_COLS - 1) * BLOCK_GAP) / BLOCK_COLS;

    // Punktacja
    inline int POINTS_PER_HIT = 10;
    inline int POINTS_PER_DESTROY = 20;

    bool loadFromFile(const std::string& filename);

}