#include "game.h"

#include <gtest/gtest.h>

#include <algorithm>
#include <random>
#include <stdexcept>
#include <vector>

using snake::Cell;
using snake::Direction;
using snake::Game;
using snake::State;

namespace {

std::size_t firstFree(std::size_t /*count*/) {
    return 0;
}

std::size_t lastFree(std::size_t count) {
    return count - 1;
}

void steps(Game& game, int count) {
    for (int i = 0; i < count; ++i) {
        game.step();
    }
}

void turnAndStep(Game& game, Direction direction) {
    game.turn(direction);
    game.step();
}

const Cell& head(const Game& game) {
    return game.snake().front();
}

} // namespace

TEST(Game, IsEmptyBeforeTheStart) {
    const Game game{10, 8, firstFree};
    EXPECT_EQ(game.columns(), 10);
    EXPECT_EQ(game.rows(), 8);
    EXPECT_EQ(game.state(), State::Ready);
    EXPECT_TRUE(game.snake().empty());
    EXPECT_FALSE(game.apple().has_value());
    EXPECT_EQ(game.applesEaten(), 0);
}

TEST(Game, RefusesFieldWithoutRoomForTheSnake) {
    EXPECT_THROW((Game{3, 3, firstFree}), std::invalid_argument);
    EXPECT_THROW((Game{4, 0, firstFree}), std::invalid_argument);
    EXPECT_NO_THROW((Game{4, 1, firstFree}));
}

TEST(Game, StartsInTheMiddleWithNoApplesEaten) {
    Game game{10, 10, firstFree};
    game.start();
    EXPECT_EQ(game.state(), State::Running);
    EXPECT_EQ(game.snake(), (std::deque<Cell>{{5, 5}, {4, 5}, {3, 5}}));
    EXPECT_EQ(game.apple(), (Cell{0, 0}));
    EXPECT_EQ(game.applesEaten(), 0);
}

TEST(Game, MovesInEveryDirection) {
    Game game{10, 10, firstFree};
    game.start();
    game.step();
    EXPECT_EQ(head(game), (Cell{6, 5}));
    turnAndStep(game, Direction::Up);
    EXPECT_EQ(head(game), (Cell{6, 4}));
    turnAndStep(game, Direction::Left);
    EXPECT_EQ(head(game), (Cell{5, 4}));
    turnAndStep(game, Direction::Up);
    turnAndStep(game, Direction::Right);
    turnAndStep(game, Direction::Down);
    EXPECT_EQ(game.snake(), (std::deque<Cell>{{6, 4}, {6, 3}, {5, 3}}));
}

TEST(Game, IgnoresTurnBack) {
    Game game{10, 10, firstFree};
    game.start();
    turnAndStep(game, Direction::Left);
    EXPECT_EQ(head(game), (Cell{6, 5}));
    EXPECT_EQ(game.state(), State::Running);
}

TEST(Game, QuickTurnsAreMadeOneByOne) {
    Game game{10, 10, firstFree};
    game.start();
    // Both keys are pressed before the next step. The snake must not turn back into itself.
    game.turn(Direction::Up);
    game.turn(Direction::Left);
    game.step();
    EXPECT_EQ(head(game), (Cell{5, 4}));
    game.step();
    EXPECT_EQ(head(game), (Cell{4, 4}));
    EXPECT_EQ(game.state(), State::Running);
}

TEST(Game, KeepsNoMoreThanTwoTurns) {
    Game game{10, 10, firstFree};
    game.start();
    game.turn(Direction::Up);
    game.turn(Direction::Left);
    game.turn(Direction::Down);
    steps(game, 3);
    EXPECT_EQ(head(game), (Cell{3, 4}));
}

TEST(Game, GrowsWhenItEatsAnApple) {
    // The first free cell for the first apple, the last one for the others.
    int apples = 0;
    Game game{10, 1, [&apples](std::size_t count) { return apples++ == 0 ? count - 4 : count - 1; }};
    game.start();
    ASSERT_EQ(game.apple(), (Cell{6, 0}));
    game.step();
    EXPECT_EQ(game.applesEaten(), 1);
    EXPECT_EQ(game.snake(), (std::deque<Cell>{{6, 0}, {5, 0}, {4, 0}, {3, 0}}));
    EXPECT_EQ(game.apple(), (Cell{9, 0}));
}

TEST(Game, IsOverAtEveryWallAtOnce) {
    for (const Direction direction : {Direction::Right, Direction::Up, Direction::Down}) {
        Game game{10, 10, firstFree};
        game.start();
        game.turn(direction);
        const int free = direction == Direction::Up ? 5 : 4;
        steps(game, free);
        EXPECT_EQ(game.state(), State::Running);
        const auto before = game.snake();
        game.step();
        EXPECT_EQ(game.state(), State::GameOver);
        EXPECT_EQ(game.snake(), before);
    }

    Game game{10, 10, lastFree};
    game.start();
    turnAndStep(game, Direction::Up);
    game.turn(Direction::Left);
    steps(game, 5);
    EXPECT_EQ(head(game), (Cell{0, 4}));
    EXPECT_EQ(game.state(), State::Running);
    game.step();
    EXPECT_EQ(game.state(), State::GameOver);
}

TEST(Game, IsOverWhenTheSnakeBitesItself) {
    // Every apple is right in front of the head: the snake is 5 cells long after two steps.
    Game* self = nullptr;
    Game game{10, 10, [&self](std::size_t /*count*/) {
                  const Cell& front = self->snake().front();
                  // Free cells above the row of the snake, then the ones to the left of it in the row.
                  const int left = front.x - static_cast<int>(self->snake().size()) + 1;
                  return static_cast<std::size_t>(front.y) * 10 + static_cast<std::size_t>(left);
              }};
    self = &game;
    game.start();
    steps(game, 2);
    ASSERT_EQ(game.snake().size(), 5U);
    turnAndStep(game, Direction::Down);
    turnAndStep(game, Direction::Left);
    EXPECT_EQ(game.state(), State::Running);
    turnAndStep(game, Direction::Up);
    EXPECT_EQ(game.state(), State::GameOver);
}

TEST(Game, HeadMayEnterTheCellThatTheTailLeaves) {
    int apples = 0;
    Game game{4, 2, [&apples](std::size_t count) { return apples++ == 0 ? count - 1 : 0; }};
    game.start();
    game.step(); // eats the apple, the snake is 4 cells long
    ASSERT_EQ(game.snake(), (std::deque<Cell>{{3, 1}, {2, 1}, {1, 1}, {0, 1}}));
    ASSERT_EQ(game.apple(), (Cell{0, 0}));
    turnAndStep(game, Direction::Up);
    turnAndStep(game, Direction::Left);
    // The snake is a square now, and the tail is under the head.
    ASSERT_EQ(game.snake(), (std::deque<Cell>{{2, 0}, {3, 0}, {3, 1}, {2, 1}}));
    turnAndStep(game, Direction::Down);
    EXPECT_EQ(game.state(), State::Running);
    EXPECT_EQ(head(game), (Cell{2, 1}));
}

TEST(Game, IsWonWhenTheSnakeFillsTheField) {
    Game game{4, 2, firstFree};
    game.start();
    // Round and round the field.
    for (int i = 0; i < 100 && game.state() == State::Running; ++i) {
        const Cell& front = head(game);
        if (front.y == 1 && front.x == 3) {
            game.turn(Direction::Up);
        } else if (front.y == 0 && front.x == 3) {
            game.turn(Direction::Left);
        } else if (front.y == 0 && front.x == 0) {
            game.turn(Direction::Down);
        } else if (front.y == 1 && front.x == 0) {
            game.turn(Direction::Right);
        }
        game.step();
    }
    EXPECT_EQ(game.state(), State::Won);
    EXPECT_EQ(game.snake().size(), 8U);
    EXPECT_EQ(game.applesEaten(), 5);
    EXPECT_FALSE(game.apple().has_value());
}

TEST(Game, DoesNotMoveOrTurnWhilePaused) {
    Game game{10, 10, firstFree};
    game.start();
    game.pause();
    EXPECT_EQ(game.state(), State::Paused);
    turnAndStep(game, Direction::Up);
    EXPECT_EQ(head(game), (Cell{5, 5}));
    game.start();
    game.step();
    EXPECT_EQ(game.state(), State::Running);
    EXPECT_EQ(head(game), (Cell{6, 5}));
}

TEST(Game, PauseDoesNothingWhenTheGameIsNotRunning) {
    Game game{10, 10, firstFree};
    game.pause();
    EXPECT_EQ(game.state(), State::Ready);
    game.start();
    EXPECT_EQ(game.state(), State::Running);
}

TEST(Game, StartDoesNotRestartRunningGame) {
    Game game{10, 10, firstFree};
    game.start();
    game.step();
    game.start();
    EXPECT_EQ(head(game), (Cell{6, 5}));
}

TEST(Game, StopClearsTheField) {
    Game game{10, 10, firstFree};
    game.start();
    game.stop();
    game.step();
    EXPECT_EQ(game.state(), State::Ready);
    EXPECT_TRUE(game.snake().empty());
    EXPECT_FALSE(game.apple().has_value());
}

TEST(Game, NewRoundForgetsTheOldOne) {
    Game game{10, 10, firstFree};
    game.start();
    game.turn(Direction::Up);
    steps(game, 6);
    ASSERT_EQ(game.state(), State::GameOver);
    game.start();
    EXPECT_EQ(game.state(), State::Running);
    game.step();
    EXPECT_EQ(game.snake(), (std::deque<Cell>{{6, 5}, {5, 5}, {4, 5}}));
}

TEST(Game, KeepsItsRulesInRandomGames) {
    std::mt19937 random{1}; // NOLINT(cert-msc32-c,cert-msc51-cpp): the same games in every run
    for (int round = 0; round < 300; ++round) {
        Game game{6, 5, [&random](std::size_t count) { return random() % count; }};
        game.start();
        for (int i = 0; i < 500 && game.state() == State::Running; ++i) {
            game.turn(static_cast<Direction>(random() % 4));
            game.step();

            const auto& cells = game.snake();
            ASSERT_EQ(static_cast<int>(cells.size()), Game::startLength + game.applesEaten());
            for (auto cell = cells.begin(); cell != cells.end(); ++cell) {
                ASSERT_TRUE(cell->x >= 0 && cell->x < 6 && cell->y >= 0 && cell->y < 5);
                ASSERT_EQ(std::find(std::next(cell), cells.end(), *cell), cells.end());
            }
            if (const auto& apple = game.apple()) {
                ASSERT_EQ(std::find(cells.begin(), cells.end(), *apple), cells.end());
            }
        }
        EXPECT_NE(game.state(), State::Running);
    }
}
