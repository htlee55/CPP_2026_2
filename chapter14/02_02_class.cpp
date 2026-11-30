#include <iostream>
#include <vector>
template<typename T>
class Box {
    T value;
public:
    explicit Box(T v) : value(v) {}
    T get() const { return value; }
};
int main() {
    Box<int> score(100);
    Box<float> speed(2.5f);
    std::vector<Box<int>> scores;
    scores.push_back(score);
    std::cout << scores[0].get() << ' ' << speed.get() << '\n';
}
