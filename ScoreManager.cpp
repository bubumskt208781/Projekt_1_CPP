#include "ScoreManager.h"
#include <algorithm>
#include <fstream>

ScoreManager::ScoreManager(std::size_t maxScores)
    : m_maxScores(maxScores)
{
}

void ScoreManager::sortAndTrim()
{
    // Sortowanie malejaco (najwyzszy wynik na poczatku)
    std::sort(m_scores.begin(), m_scores.end(), [](int a, int b) {
        return a > b;
    });

    if (m_scores.size() > m_maxScores) {
        m_scores.resize(m_maxScores);
    }
}

void ScoreManager::addScore(int score)
{
    if (score < 0) {
        return; // odrzucamy niepoprawne ujemne wyniki
    }
    m_scores.push_back(score);
    sortAndTrim();
}

bool ScoreManager::saveToFile(const std::string& filename) const
{
    std::ofstream file(filename);
    if (!file.is_open()) {
        return false;
    }

    for (int score : m_scores) {
        file << score << "\n";
    }
    return true;
}

bool ScoreManager::loadFromFile(const std::string& filename)
{
    std::ifstream file(filename);
    if (!file.is_open()) {
        return false;
    }

    std::vector<int> loaded;
    int value = 0;
    while (file >> value) {
        if (value >= 0) {
            loaded.push_back(value);
        }
    }

    m_scores = loaded;
    sortAndTrim();
    return true;
}

void ScoreManager::clear()
{
    m_scores.clear();
}