#pragma once
#include "Algorithms.hpp"
#include <string>

class Game {
public:
    void run();
private:
    static constexpr int width = 900, height = 600, groundY = 515;
    const Point launchPoint{85, groundY - 25};
    const Point target{730, groundY - 65};
    double angleDegrees = 45.0, speed = 380.0, elapsed = 0.0;
    bool flying = false, finished = false, hit = false, running = true;
    Point ball = launchPoint;
    void handleInput();
    void update(double dt);
    void render() const;
    void pixel(Point p, int color) const;
    void line(Point a, Point b, int color) const;
    void circle(Point center, int radius, int color) const;
    void filledCircle(Point center, int radius, int color) const;
    void label(int x, int y, const std::string& value, int color) const;
};
