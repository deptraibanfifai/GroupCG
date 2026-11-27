#include "Algorithms.hpp"

#include <cmath>
#include <cstdlib>

std::vector<Point> lineBresenham(Point start, Point end) {
    std::vector<Point> pixels;
    int dx = std::abs(end.x - start.x);
    int dy = std::abs(end.y - start.y);
    int stepX = start.x < end.x ? 1 : -1;
    int stepY = start.y < end.y ? 1 : -1;
    int error = dx - dy;

    while (true) {
        pixels.push_back(start);
        if (start.x == end.x && start.y == end.y) break;
        int twiceError = 2 * error;
        if (twiceError > -dy) { error -= dy; start.x += stepX; }
        if (twiceError < dx) { error += dx; start.y += stepY; }
    }
    return pixels;
}

std::vector<Point> circleMidpoint(Point center, int radius) {
    std::vector<Point> pixels;
    if (radius < 0) return pixels;
    int x = 0;
    int y = radius;
    int decision = 1 - radius;

    while (x <= y) {
        pixels.push_back({center.x + x, center.y + y});
        pixels.push_back({center.x - x, center.y + y});
        pixels.push_back({center.x + x, center.y - y});
        pixels.push_back({center.x - x, center.y - y});
        pixels.push_back({center.x + y, center.y + x});
        pixels.push_back({center.x - y, center.y + x});
        pixels.push_back({center.x + y, center.y - x});
        pixels.push_back({center.x - y, center.y - x});
        ++x;
        if (decision < 0) decision += 2 * x + 1;
        else { --y; decision += 2 * (x - y) + 1; }
    }
    return pixels;
}

Point projectilePosition(Point start, double speed, double angleRadians,
                         double gravity, double time) {
    double x = start.x + speed * std::cos(angleRadians) * time;
    double y = start.y - speed * std::sin(angleRadians) * time
                     + 0.5 * gravity * time * time;
    return {static_cast<int>(std::lround(x)), static_cast<int>(std::lround(y))};
}
