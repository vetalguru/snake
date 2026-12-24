#ifndef SNAKEWIDGET_H
#define SNAKEWIDGET_H

#include <QImage>
#include <QTimer>
#include <QWidget>

#include "game.h"

// Shows the game and passes the keyboard and the timer to it.
class SnakeWidget : public QWidget {
    Q_OBJECT

public:
    explicit SnakeWidget(QWidget* parent = nullptr);
    SnakeWidget(snake::Game game, QWidget* parent);

    [[nodiscard]] const snake::Game& game() const { return m_game; }
    [[nodiscard]] QRect fieldRect() const;
    [[nodiscard]] QRect cellRect(const snake::Cell& cell) const;
    [[nodiscard]] QSize sizeHint() const override;

signals:
    void appleCounterChanged(int number);
    void snakeSizeChanged(int size);

public slots:
    void startGame();
    // Pauses the game, or goes on with a paused one.
    void togglePause();
    void stopGame();
    // Moves the snake by one cell. The timer calls it while the game is running.
    void advance();

protected:
    void paintEvent(QPaintEvent* event) override;
    void keyPressEvent(QKeyEvent* event) override;
    void focusOutEvent(QFocusEvent* event) override;

private:
    [[nodiscard]] int cellSize() const;
    void refresh();
    void drawMessage(QPainter& painter);

    snake::Game m_game;
    QTimer m_timer;

    QImage m_appleImage{":/apple.png"};
    QImage m_bodyImage{":/body.png"};
    QImage m_headImage{":/head.png"};
};

#endif // SNAKEWIDGET_H
