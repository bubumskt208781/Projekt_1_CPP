#include "Hud.h"
#include <iostream>
#include <string>

Hud::Hud(float width, float height)
    : m_width(width),
      m_height(height),
      m_scoreText(m_font),
      m_hintText(m_font),
      m_endTitleText(m_font),
      m_endInfoText(m_font)
{
    m_fontLoaded = m_font.openFromFile("arial.ttf");
    if (!m_fontLoaded) {
        std::cerr << "BLAD: Hud nie mogl wczytac czcionki arial.ttf!\n";
        return;
    }

    m_scoreText.setCharacterSize(20);
    m_scoreText.setFillColor(sf::Color::White);
    m_scoreText.setPosition({15.f, 10.f});
    setScore(0);

    m_hintText.setCharacterSize(16);
    m_hintText.setFillColor(sf::Color(180, 180, 180));
    m_hintText.setString("F5 - Zapisz   |   ESC - Menu");
    m_hintText.setPosition({m_width - 240.f, 12.f});

    // Polprzezroczyste przyciemnienie planszy pod ekranem koncowym
    m_overlay.setSize({m_width, m_height});
    m_overlay.setFillColor(sf::Color(0, 0, 0, 180));

    m_endTitleText.setCharacterSize(48);
    m_endTitleText.setStyle(sf::Text::Bold);

    m_endInfoText.setCharacterSize(24);
    m_endInfoText.setFillColor(sf::Color::White);
}

void Hud::centerText(sf::Text& text, float x, float y)
{
    sf::FloatRect bounds = text.getLocalBounds();
    text.setOrigin({bounds.position.x + bounds.size.x / 2.f,
                    bounds.position.y + bounds.size.y / 2.f});
    text.setPosition({x, y});
}

void Hud::setScore(int score)
{
    if (!m_fontLoaded) return;
    m_scoreText.setString("Wynik: " + std::to_string(score));
}

void Hud::setEndScreen(bool victory, int finalScore)
{
    if (!m_fontLoaded) return;

    if (victory) {
        m_endTitleText.setString("WYGRANA!");
        m_endTitleText.setFillColor(sf::Color::Green);
    } else {
        m_endTitleText.setString("KONIEC GRY");
        m_endTitleText.setFillColor(sf::Color::Red);
    }
    centerText(m_endTitleText, m_width / 2.f, m_height * 0.35f);

    m_endInfoText.setString(
        "Twoj wynik: " + std::to_string(finalScore) +
        "\n\nENTER - Zagraj ponownie\nESC - Powrot do menu"
    );
    centerText(m_endInfoText, m_width / 2.f, m_height * 0.58f);
}

void Hud::drawGameplay(sf::RenderTarget& target) const
{
    if (!m_fontLoaded) return;
    target.draw(m_scoreText);
    target.draw(m_hintText);
}

void Hud::drawEndScreen(sf::RenderTarget& target) const
{
    target.draw(m_overlay);
    if (!m_fontLoaded) return;
    target.draw(m_endTitleText);
    target.draw(m_endInfoText);
}