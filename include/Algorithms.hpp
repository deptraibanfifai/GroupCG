#pragma once

#include <vector>

struct Point {
    int x;
    int y;
};

// Bresenham: trả về các pixel của đoạn thẳng ở mọi hướng.
std::vector<Point> lineBresenham(Point start, Point end);

// Midpoint: trả về các pixel trên đường tròn tâm center, bán kính radius.
std::vector<Point> circleMidpoint(Point center, int radius);

// Quỹ đạo ném xiên trong hệ tọa độ màn hình (trục y hướng xuống).
Point projectilePosition(Point start, double speed, double angleRadians,
                         double gravity, double time);
