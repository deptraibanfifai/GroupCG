#include "Algorithms.hpp"

#include <algorithm>
#include <cassert>
#include <cmath>

int main() {
    auto line = lineBresenham({3, 8}, {-2, 1});
    assert(line.front().x == 3 && line.front().y == 8);
    assert(line.back().x == -2 && line.back().y == 1);
    for (std::size_t i = 1; i < line.size(); ++i) {
        assert(std::abs(line[i].x - line[i - 1].x) <= 1);
        assert(std::abs(line[i].y - line[i - 1].y) <= 1);
    }
    auto circle = circleMidpoint({10, 10}, 5);
    assert(std::any_of(circle.begin(), circle.end(), [](Point p) {
        return p.x == 10 && p.y == 15;
    }));
    assert(std::any_of(circle.begin(), circle.end(), [](Point p) {
        return p.x == 15 && p.y == 10;
    }));
    auto p = projectilePosition({0, 100}, 10, 0.0, 10.0, 2.0);
    assert(p.x == 20 && p.y == 120);
}
