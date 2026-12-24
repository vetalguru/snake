#include "game.h"

#include <algorithm>
#include <iterator>
#include <stdexcept>
#include <utility>
#include <vector>

namespace snake {

namespace {

constexpr std::size_t maxTurns{2};

bool isHorizontal(Direction direction) {
    return direction == Direction::Left || direction == Direction::Right;
}

} // namespace

Game::Game(int columns, int rows, RandomIndex randomIndex)
    : m_columns{columns}, m_rows{rows}, m_randomIndex{std::move(randomIndex)} {
    // The snake starts in the middle, and its body lies to the left of the head.
    if (columns / 2 < startLength - 1 || rows < 1) {
        throw std::invalid_argument("The field is too small");
    }
}

void Game::start() {
    if (m_state == State::Paused) {
        m_state = State::Running;
    }
    if (m_state == State::Running) {
        return;
    }

    m_snake.clear();
    for (int i = 0; i < startLength; ++i) {
        m_snake.push_back({m_columns / 2 - i, m_rows / 2});
    }
    m_direction = Direction::Right;
    m_turns.clear();
    m_applesEaten = 0;
    m_state = State::Running;
    placeApple();
}

void Game::pause() {
    if (m_state == State::Running) {
        m_state = State::Paused;
    }
}

void Game::stop() {
    m_state = State::Ready;
    m_snake.clear();
    m_apple.reset();
    m_applesEaten = 0;
}

void Game::turn(Direction direction) {
    const Direction last = m_turns.empty() ? m_direction : m_turns.back();
    if (m_state != State::Running || m_turns.size() == maxTurns ||
        isHorizontal(direction) == isHorizontal(last)) {
        return;
    }
    m_turns.push_back(direction);
}

void Game::step() {
    if (m_state != State::Running) {
        return;
    }
    if (!m_turns.empty()) {
        m_direction = m_turns.front();
        m_turns.pop_front();
    }

    const Cell head = nextHead();
    // The tail leaves its cell in the same step, so the head may enter it. There is never an apple there.
    const auto tail = std::prev(m_snake.cend());
    if (!isInside(head) || std::find(m_snake.cbegin(), tail, head) != tail) {
        m_state = State::GameOver;
        return;
    }

    m_snake.push_front(head);
    if (head == m_apple) {
        ++m_applesEaten;
        placeApple();
    } else {
        m_snake.pop_back();
    }
}

Cell Game::nextHead() const {
    Cell head = m_snake.front();
    switch (m_direction) {
    case Direction::Left:
        --head.x;
        break;
    case Direction::Right:
        ++head.x;
        break;
    case Direction::Up:
        --head.y;
        break;
    case Direction::Down:
        ++head.y;
        break;
    }
    return head;
}

bool Game::isInside(const Cell& cell) const {
    return cell.x >= 0 && cell.x < m_columns && cell.y >= 0 && cell.y < m_rows;
}

void Game::placeApple() {
    std::vector<Cell> freeCells;
    for (int y = 0; y < m_rows; ++y) {
        for (int x = 0; x < m_columns; ++x) {
            const Cell cell{x, y};
            if (std::find(m_snake.cbegin(), m_snake.cend(), cell) == m_snake.cend()) {
                freeCells.push_back(cell);
            }
        }
    }

    if (freeCells.empty()) {
        m_apple.reset();
        m_state = State::Won;
        return;
    }
    m_apple = freeCells.at(m_randomIndex(freeCells.size()));
}

} // namespace snake
