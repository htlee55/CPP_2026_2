#include <iostream>
template<typename T>
T larger(T a, T b) { return a > b ? a : b; }
int main() {
    std::cout << larger(3, 7) << '\n';
    std::cout << larger(2.5, 1.2) << '\n';
    std::cout << larger<double>(3, 2.5) << '\n';
    // larger(3, 2.5); // conflicting deduction
}
