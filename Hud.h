#pragma once
#include <SFML/Graphics.hpp>

class Hud {
private:
    sf::Font m_font;

    bool m_fontLoaded = false;
    float m_width;
    float m_height;

    sf::Text m_scoreText;
    sf::Text m_hintText;

    sf::RectangleShape m_overlay;
    sf::Text m_endTitleText;
    sf::Text m_endInfoText;

    sf::Text m_scoresTitleText;
    sf::Text m_scoresListText;
    sf::Text m_scoresHintText;

    void centerText(sf::Text& text, float x, float y);

public:
    Hud(float width, float height);

    void setScore(int score);
    void setEndScreen(bool victory, int finalScore);
    void setScoresScreen(const std::vector<int>& scores);

    void drawGameplay(sf::RenderTarget& target) const;
    void drawEndScreen(sf::RenderTarget& target) const;
    void drawScoresScreen(sf::RenderTarget& target) const;

};

