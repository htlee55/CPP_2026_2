#include <fstream>
#include <iostream>
int main() {
    std::ofstream out("score.txt");
    if (!out) { std::cerr << "Open failed\n"; return 1; }
    out << 120 << '\n';
    if (!out) return 1;
}
