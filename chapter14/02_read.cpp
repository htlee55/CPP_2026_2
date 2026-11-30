#include <fstream>
#include <iostream>
int main() {
    std::ifstream in("score.txt");
    int score = 0;
    if (!(in >> score) || score < 0) score = 0;
    std::cout << score << '\n';
}
