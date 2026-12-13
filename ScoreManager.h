#pragma once
#include <cstddef>
#include <string>
#include <vector>

class ScoreManager {
private:
    std::vector<int> m_scores;
    std::size_t m_maxScores;

    void sortAndTrim();

public:
    explicit ScoreManager(std::size_t maxScores = 5);

    void addScore(int score);
    bool saveToFile(const std::string& filename) const;
    bool loadFromFile(const std::string& filename);
    void clear();

    const std::vector<int>& getScores() const { return m_scores; }
    std::size_t getMaxScores() const { return m_maxScores; }
};