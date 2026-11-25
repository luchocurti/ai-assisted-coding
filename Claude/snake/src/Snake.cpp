#include "Snake.hpp"

#include <algorithm>

#include "Config.hpp"

namespace {

bool isOpposite(Direction a, Direction b) {
    return (a == Direction::Up && b == Direction::Down) ||
           (a == Direction::Down && b == Direction::Up) ||
           (a == Direction::Left && b == Direction::Right) ||
           (a == Direction::Right && b == Direction::Left);
}

} // namespace

Snake::Snake() : current_(Direction::Right), pending_(Direction::Right) {
    reset();
}

void Snake::reset() {
    body_.clear();
    const int startX = Config::GRID_WIDTH / 2;
    const int startY = Config::GRID_HEIGHT / 2;
    for (int i = 0; i < 4; ++i) {
        body_.push_back({startX - i, startY});
    }
    current_ = Direction::Right;
    pending_ = Direction::Right;
}

void Snake::setDirection(Direction dir) {
    // Compare against the direction actually in use, so two quick key presses
    // within one step cannot make the snake reverse into itself.
    if (!isOpposite(current_, dir)) {
        pending_ = dir;
    }
}

void Snake::applyDirection() {
    current_ = pending_;
}

Point Snake::nextHead() const {
    Point head = body_.front();
    switch (current_) {
        case Direction::Up:    --head.y; break;
        case Direction::Down:  ++head.y; break;
        case Direction::Left:  --head.x; break;
        case Direction::Right: ++head.x; break;
    }
    return head;
}

void Snake::step(bool grow) {
    body_.push_front(nextHead());
    if (!grow) {
        body_.pop_back();
    }
}

bool Snake::occupies(const Point& p) const {
    return std::find(body_.begin(), body_.end(), p) != body_.end();
}
