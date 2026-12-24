#include <QAction>
#include <QApplication>
#include <QImage>
#include <QLabel>
#include <QMessageBox>
#include <QStatusBar>
#include <QTest>
#include <QTimer>

#include <gtest/gtest.h>

#include <string>

#include "mainwindow.h"
#include "snakewidget.h"

using snake::Cell;
using snake::Game;
using snake::State;

namespace {

// The first apple is right in front of the head, the others are in the corner.
Game appleAhead() {
    return Game{10, 10, [first = true](std::size_t /*count*/) mutable {
                    const std::size_t index = first ? 53 : 0;
                    first = false;
                    return index;
                }};
}

bool isEmpty(const SnakeWidget& widget, const QImage& picture, const Cell& cell) {
    return picture.pixelColor(widget.cellRect(cell).center()) == QColor{Qt::black};
}

class Window : public testing::Test {
protected:
    void SetUp() override {
        m_window.show();
        ASSERT_TRUE(QTest::qWaitForWindowActive(&m_window));
        ASSERT_TRUE(m_snake->hasFocus());
    }

    [[nodiscard]] State state() const { return m_snake->game().state(); }

    [[nodiscard]] std::string status() const {
        QString text;
        for (const QLabel* label : m_window.statusBar()->findChildren<QLabel*>()) {
            text += label->text();
        }
        return text.toStdString();
    }

    MainWindow m_window;
    SnakeWidget* m_snake{m_window.findChild<SnakeWidget*>()};
};

} // namespace

TEST(SnakeWidget, DrawsSnakeAndApple) {
    SnakeWidget widget{appleAhead(), nullptr};
    widget.startGame();
    ASSERT_EQ(widget.game().apple(), (Cell{6, 5}));

    const QImage picture = widget.grab().toImage();
    for (const Cell& cell : {Cell{5, 5}, Cell{4, 5}, Cell{3, 5}, Cell{6, 5}}) {
        EXPECT_FALSE(isEmpty(widget, picture, cell)) << cell.x;
    }
    EXPECT_TRUE(isEmpty(widget, picture, {7, 5}));
    EXPECT_TRUE(isEmpty(widget, picture, {2, 5}));
}

TEST(SnakeWidget, FieldFitsTheWindow) {
    SnakeWidget widget;
    EXPECT_EQ(widget.sizeHint(), (QSize{600, 600}));
    EXPECT_EQ(widget.minimumSize(), (QSize{300, 300}));

    widget.resize(300, 300);
    EXPECT_EQ(widget.fieldRect(), (QRect{0, 0, 300, 300}));
    EXPECT_EQ(widget.cellRect({29, 29}), (QRect{290, 290, 10, 10}));

    widget.resize(700, 610);
    EXPECT_EQ(widget.fieldRect().size(), (QSize{600, 600}));
    EXPECT_EQ(widget.cellRect({0, 0}).topLeft(), widget.fieldRect().topLeft());
    EXPECT_EQ(widget.cellRect({29, 29}).bottomRight(), widget.fieldRect().bottomRight());
    EXPECT_TRUE(widget.rect().contains(widget.fieldRect()));
}

TEST(SnakeWidget, CountsEatenApples) {
    SnakeWidget widget{appleAhead(), nullptr};
    int apples = -1;
    int size = -1;
    QObject::connect(&widget, &SnakeWidget::appleCounterChanged, [&apples](int number) { apples = number; });
    QObject::connect(&widget, &SnakeWidget::snakeSizeChanged, [&size](int number) { size = number; });

    widget.startGame();
    EXPECT_EQ(apples, 0);
    EXPECT_EQ(size, 3);
    widget.advance();
    EXPECT_EQ(apples, 1);
    EXPECT_EQ(size, 4);
    widget.stopGame();
    EXPECT_EQ(apples, 0);
    EXPECT_EQ(size, 0);
}

TEST(SnakeWidget, ShowsMessageUnlessTheGameIsRunning) {
    // One row and four columns: the apple is the last free cell, and the next step wins.
    SnakeWidget widget{Game{4, 1, [](std::size_t /*count*/) { return 0; }}, nullptr};
    widget.resize(400, 400);
    const auto hasText = [&widget] {
        const QImage picture = widget.grab().toImage();
        for (int y = 0; y < picture.height(); ++y) {
            for (int x = 0; x < picture.width(); ++x) {
                if (picture.pixelColor(x, y) == QColor{Qt::white}) {
                    return true;
                }
            }
        }
        return false;
    };

    EXPECT_TRUE(hasText());
    widget.startGame();
    EXPECT_FALSE(hasText());
    widget.togglePause();
    EXPECT_TRUE(hasText());
    widget.togglePause();
    widget.advance();
    EXPECT_EQ(widget.game().state(), State::Won);
    EXPECT_TRUE(hasText());

    // The message stays after the window is painted again.
    SnakeWidget lost{Game{4, 2, [](std::size_t /*count*/) { return 0; }}, nullptr};
    lost.startGame();
    lost.advance();
    lost.advance();
    ASSERT_EQ(lost.game().state(), State::GameOver);
    const QImage first = lost.grab().toImage();
    EXPECT_EQ(first, lost.grab().toImage());
    EXPECT_EQ(lost.game().state(), State::GameOver);
}

TEST_F(Window, IsPlayedWithTheKeyboard) {
    EXPECT_EQ(state(), State::Ready);
    QTest::keyClick(&m_window, Qt::Key_Return);
    EXPECT_EQ(state(), State::Running);

    const Cell start = m_snake->game().snake().front();
    const auto headAfter = [this](Qt::Key key) {
        QTest::keyClick(m_snake, key);
        m_snake->advance();
        return m_snake->game().snake().front();
    };
    EXPECT_EQ(headAfter(Qt::Key_Up), (Cell{start.x, start.y - 1}));
    EXPECT_EQ(headAfter(Qt::Key_Left), (Cell{start.x - 1, start.y - 1}));
    EXPECT_EQ(headAfter(Qt::Key_Down), (Cell{start.x - 1, start.y}));
    EXPECT_EQ(headAfter(Qt::Key_A), (Cell{start.x - 1, start.y + 1}));
    EXPECT_EQ(headAfter(Qt::Key_Right), (Cell{start.x, start.y + 1}));

    QTest::keyClick(&m_window, Qt::Key_Space);
    EXPECT_EQ(state(), State::Paused);
    QTest::keyClick(&m_window, Qt::Key_Space);
    EXPECT_EQ(state(), State::Running);
    QTest::keyClick(&m_window, Qt::Key_Escape);
    EXPECT_EQ(state(), State::Ready);
    QTest::keyClick(&m_window, Qt::Key_Enter, Qt::KeypadModifier);
    EXPECT_EQ(state(), State::Running);
}

TEST_F(Window, TimerMovesTheSnakeOnlyWhileTheGameIsRunning) {
    m_snake->startGame();
    const int start = m_snake->game().snake().front().x;
    const auto moved = [&] { return m_snake->game().snake().front().x - start; };
    EXPECT_TRUE(QTest::qWaitFor([&] { return moved() >= 2; }, 5000));

    m_snake->togglePause();
    const int paused = moved();
    QTest::qWait(400);
    EXPECT_EQ(moved(), paused);
}

TEST_F(Window, StatusBarShowsApplesAndSize) {
    EXPECT_EQ(status(), "Apple number: 0| Snake size: 0");
    m_snake->startGame();
    EXPECT_EQ(status(), "Apple number: 0| Snake size: 3");
}

TEST_F(Window, AboutDialogPausesTheGame) {
    m_snake->startGame();
    QString text;
    QTimer::singleShot(100, &m_window, [&text] {
        auto* dialog = qobject_cast<QMessageBox*>(QApplication::activeModalWidget());
        ASSERT_NE(dialog, nullptr);
        text = dialog->text();
        dialog->close();
    });
    for (QAction* action : m_window.findChildren<QAction*>()) {
        if (action->text() == "&About ...") {
            action->trigger();
        }
    }
    EXPECT_TRUE(text.startsWith("Snake " SNAKE_VERSION));
    EXPECT_EQ(state(), State::Paused);
}

TEST_F(Window, ClosesWithCtrlQ) {
    QTest::keyClick(&m_window, Qt::Key_Q, Qt::ControlModifier);
    EXPECT_FALSE(m_window.isVisible());
}
