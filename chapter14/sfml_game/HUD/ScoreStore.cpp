#include "ScoreStore.hpp"
#include <fstream>
int ScoreStore::load() const {
    std::ifstream in(path);
    int score = 0;
    if (!(in >> score) || score < 0) return 0;
    std::string extra;
    if (in >> extra) return 0;
    return score;
}
bool ScoreStore::save(int score) const {
    std::ofstream out(path);
    if (!out) return false;
    out << score << '\n';
    out.close();
    return !out.fail();
}
