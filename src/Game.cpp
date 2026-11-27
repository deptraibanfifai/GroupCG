#include "Game.hpp"
#include <graphics.h>
#include <algorithm>
#include <chrono>
#include <cmath>
#include <sstream>

namespace {
constexpr double pi = 3.14159265358979323846;
constexpr int ballRadius = 11, targetRadius = 25;
constexpr double gravity = 450.0;
int rgb(int r, int g, int b) { return COLOR(r, g, b); }
}

void Game::run() {
    // dbflag=true: ve vao bo dem an, chi hien thi khi hoan tat khung hinh.
    initwindow(width, height, "GroupCG - Ban bong vao muc tieu", 0, 0, true);
    auto previous = std::chrono::steady_clock::now();
    while (running) {
        auto now = std::chrono::steady_clock::now();
        double dt = std::min(std::chrono::duration<double>(now - previous).count(), 0.05);
        previous = now;
        handleInput();
        update(dt);
        if (running) {
            render();
            swapbuffers();
        }
        delay(16);
    }
    closegraph();
}

void Game::handleInput() {
    while (kbhit()) {
        int key = getch();
        // Windows gui tien to 0 hoac 224 truoc ma phim mui ten.
        if (key == 0 || key == 224) {
            int arrow = getch();
            if (flying) continue;
            switch (arrow) {
                case 72: angleDegrees = std::min(80.0, angleDegrees + 2.0); break;
                case 80: angleDegrees = std::max(10.0, angleDegrees - 2.0); break;
                case 77: speed = std::min(650.0, speed + 10.0); break;
                case 75: speed = std::max(100.0, speed - 10.0); break;
                default: break;
            }
            continue;
        }
        switch (key) {
            case 27: running = false; break;
            case 'r': case 'R':
                flying = finished = hit = false;
                elapsed = 0.0;
                ball = launchPoint;
                break;
            case ' ':
                if (!flying && !finished) { flying = true; elapsed = 0.0; }
                break;
            default: break;
        }
    }
}

void Game::update(double dt) {
    if (!flying) return;
    elapsed += dt;
    ball = projectilePosition(launchPoint, speed, angleDegrees * pi / 180.0,
                              gravity, elapsed);
    int dx = ball.x - target.x, dy = ball.y - target.y;
    if (dx * dx + dy * dy <= (ballRadius + targetRadius) * (ballRadius + targetRadius)) {
        hit = true;
        flying = false;
        finished = true;
    } else if (ball.y + ballRadius >= groundY || ball.x - ballRadius >= width) {
        flying = false;
        finished = true;
    }
}

void Game::pixel(Point p, int color) const {
    if (p.x >= 0 && p.y >= 0 && p.x < width && p.y < height)
        putpixel(p.x, p.y, color);
}
void Game::line(Point a, Point b, int color) const {
    for (Point p : lineBresenham(a, b)) pixel(p, color);
}
void Game::circle(Point center, int radius, int color) const {
    for (Point p : circleMidpoint(center, radius)) pixel(p, color);
}
void Game::filledCircle(Point center, int radius, int color) const {
    for (int r = 0; r <= radius; ++r) circle(center, r, color);
}
void Game::label(int x, int y, const std::string& value, int color) const {
    setcolor(color);
    std::string writable = value;
    outtextxy(x, y, writable.data());
}

void Game::render() const {
    setbkcolor(rgb(235, 246, 255));
    cleardevice();
    setfillstyle(SOLID_FILL, rgb(218, 235, 198));
    bar(0, groundY, width - 1, height - 1);
    line({0, groundY}, {width - 1, groundY}, rgb(52, 95, 62));
    for (int offset = -5; offset <= 5; ++offset)
        line({launchPoint.x, launchPoint.y + offset},
             {launchPoint.x + 45, launchPoint.y + offset - 25}, rgb(48, 64, 91));
    filledCircle(launchPoint, 18, rgb(65, 86, 117));
    filledCircle(target, targetRadius, rgb(204, 55, 64));
    filledCircle(target, 16, WHITE);
    filledCircle(target, 7, rgb(204, 55, 64));
    line({target.x, target.y + targetRadius}, {target.x, groundY}, rgb(69, 76, 79));
    if (!flying && !finished) {
        for (int i = 1; i <= 60; ++i) {
            Point p = projectilePosition(launchPoint, speed, angleDegrees * pi / 180.0,
                                         gravity, i * 0.04);
            if (p.y >= groundY || p.x >= width) break;
            if (i % 2 == 0) filledCircle(p, 2, rgb(117, 146, 174));
        }
    }
    filledCircle(ball, ballRadius, rgb(242, 154, 48));
    circle(ball, ballRadius, rgb(157, 84, 20));
    std::ostringstream status;
    status << "Goc: " << static_cast<int>(angleDegrees)
           << " do    Luc: " << static_cast<int>(speed);
    label(15, 15, status.str(), BLACK);
    label(15, 38, "Mui ten: chinh goc/luc | Space: ban | R: choi lai | Esc: thoat", BLACK);
    if (finished)
        label(380, 90, hit ? "TRUNG DICH!" : "TRUOT! Bam R de choi lai.",
              hit ? rgb(0, 115, 30) : rgb(180, 50, 50));
}
