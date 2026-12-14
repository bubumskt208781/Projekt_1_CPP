#include "Config.h"
#include <fstream>
#include <sstream>


namespace Config {

    bool loadFromFile(const std::string& filename) 
    {
    std::ifstream file(filename);
    if (!file.is_open()) {
        return false;
    }

    bool hasPaddleStartX = false;
    bool hasBallStartX = false;

    std::string line;
    while (std::getline(file, line)) 
    {
        std::istringstream iss(line);
        std::string key;

        if (!(iss >> key) || key[0] == '#') 
        {
            continue;
        }

        if      (key == "WINDOW_WIDTH_PX")      iss >> WINDOW_WIDTH_PX;
        else if (key == "WINDOW_HEIGHT_PX")     iss >> WINDOW_HEIGHT_PX;
        else if (key == "FPS_LIMIT")            iss >> FPS_LIMIT;
        else if (key == "MAX_DT")               iss >> MAX_DT;
        else if (key == "PADDLE_WIDTH")         iss >> PADDLE_WIDTH;
        else if (key == "PADDLE_HEIGHT")        iss >> PADDLE_HEIGHT;
        else if (key == "PADDLE_START_X")       { if (iss >> PADDLE_START_X) hasPaddleStartX = true; }
        else if (key == "PADDLE_START_Y")       iss >> PADDLE_START_Y;
        else if (key == "PADDLE_SPEED")         iss >> PADDLE_SPEED;
        else if (key == "BALL_RADIUS")          iss >> BALL_RADIUS;
        else if (key == "BALL_START_X")         { if (iss >> BALL_START_X) hasBallStartX = true; }
        else if (key == "BALL_START_Y")         iss >> BALL_START_Y;
        else if (key == "BALL_START_VX")        iss >> BALL_START_VX;
        else if (key == "BALL_START_VY")        iss >> BALL_START_VY;
        else if (key == "BLOCK_COLS")           iss >> BLOCK_COLS;
        else if (key == "BLOCK_ROWS")           iss >> BLOCK_ROWS;
        else if (key == "BLOCK_GAP")            iss >> BLOCK_GAP;
        else if (key == "BLOCK_TOP_OFFSET")     iss >> BLOCK_TOP_OFFSET;
        else if (key == "BLOCK_HEIGHT")         iss >> BLOCK_HEIGHT;
        else if (key == "POINTS_PER_HIT")       iss >> POINTS_PER_HIT;
        else if (key == "POINTS_PER_DESTROY")   iss >> POINTS_PER_DESTROY;
    }

    // Dodaje zabezpieczenia przed błędnymi danymi w pliku konfiguracyjnym
    if (WINDOW_WIDTH_PX < 200)  WINDOW_WIDTH_PX = 800;
    if (WINDOW_HEIGHT_PX < 200) WINDOW_HEIGHT_PX = 600;
    if (FPS_LIMIT == 0)         FPS_LIMIT = 60;
    if (MAX_DT <= 0.f)          MAX_DT = 0.05f;
    if (BLOCK_COLS < 1)         BLOCK_COLS = 6;
    if (BLOCK_ROWS < 1)         BLOCK_ROWS = 3;
    
    WINDOW_WIDTH = static_cast<float>(WINDOW_WIDTH_PX);
    WINDOW_HEIGHT = static_cast<float>(WINDOW_HEIGHT_PX);

    if (!hasPaddleStartX) PADDLE_START_X = WINDOW_WIDTH / 2.f;
    if (!hasBallStartX)   BALL_START_X   = WINDOW_WIDTH / 2.f;

    BLOCK_WIDTH = (WINDOW_WIDTH - (BLOCK_COLS - 1) * BLOCK_GAP) / BLOCK_COLS;

    return true;
    }
}