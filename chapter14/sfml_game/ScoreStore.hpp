#pragma once
#include <string>
class ScoreStore {
    std::string path;
public:
    explicit ScoreStore(const std::string& file) : path(file) {}
    int load() const;
    bool save(int score) const;
};
