#ifndef GAME_H
#define GAME_H

#include <cstddef>
#include <cstdint>
#include <deque>
#include <functional>
#include <optional>

namespace snake {

struct Cell {
    int x;
    int y;
};

inline bool operator==(const Cell& a, const Cell& b) {
    return a.x == b.x && a.y == b.y;
}

enum class Direction : std::uint8_t { Left, Right, Up, Down };

enum class State : std::uint8_t { Ready, Running, Paused, GameOver, Won };

// The rules of the game. Knows nothing about the window, the timer and the keyboard.
class Game {
public:
    // Returns a number from 0 up to, but not including, its argument.
    using RandomIndex = std::function<std::size_t(std::size_t)>;

    static constexpr int startLength{3};

    Game(int columns, int rows, RandomIndex randomIndex);

    // Starts a new round, or goes on with a paused one.
    void start();
    void pause();
    // Ends the round and clears the field.
    void stop();

    // Turns are kept until the next steps, one for each, so that quick key presses are not lost
    // and cannot turn the snake back into itself.
    void turn(Direction direction);
    // Moves the snake by one cell.
    void step();

    [[nodiscard]] int columns() const { return m_columns; }
    [[nodiscard]] int rows() const { return m_rows; }
    [[nodiscard]] State state() const { return m_state; }
    // The head is the first.
    [[nodiscard]] const std::deque<Cell>& snake() const { return m_snake; }
    [[nodiscard]] const std::optional<Cell>& apple() const { return m_apple; }
    [[nodiscard]] int applesEaten() const { return m_applesEaten; }

private:
    [[nodiscard]] Cell nextHead() const;
    [[nodiscard]] bool isInside(const Cell& cell) const;
    void placeApple();

    int m_columns;
    int m_rows;
    RandomIndex m_randomIndex;

    State m_state{State::Ready};
    std::deque<Cell> m_snake;
    std::optional<Cell> m_apple;
    int m_applesEaten{0};

    Direction m_direction{Direction::Right};
    std::deque<Direction> m_turns;
};

} // namespace snake

#endif // GAME_H
