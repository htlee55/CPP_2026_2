#include <fstream>
#include <iostream>
#include <string>
int main() {
    { std::ofstream out("history.txt", std::ios::app);
      if (!out) return 1;
      out << "score 120\n"; }
    std::ifstream in("history.txt");
    std::string line;
    while (std::getline(in, line)) std::cout << line << '\n';
}
