#ifndef SNAKE_HPP
#define SNAKE_HPP

#include <deque>

struct Point {
    int x;
    int y;

    bool operator==(const Point& other) const { return x == other.x && y == other.y; }
};

enum class Direction { Up, Down, Left, Right };

class Snake {
public:
    Snake();

    void reset();

    // Requests a direction change; ignored if it would reverse the snake.
    void setDirection(Direction dir);

    // Commits the requested direction (call once per game step, before moving).
    void applyDirection();

    Point nextHead() const;

    // Moves one cell forward; if grow is true the tail is kept.
    void step(bool grow);

    bool occupies(const Point& p) const;

    const std::deque<Point>& body() const { return body_; }

private:
    std::deque<Point> body_;  // front = head
    Direction current_;
    Direction pending_;
};

#endif // SNAKE_HPP
