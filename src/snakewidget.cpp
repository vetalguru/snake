#include "snakewidget.h"

#include <QKeyEvent>
#include <QPainter>
#include <QRandomGenerator>

#include <algorithm>
#include <utility>

namespace {

constexpr int fieldColumns{30};
constexpr int fieldRows{30};
constexpr int stepDelay{150};
constexpr int minCellSize{10};
constexpr int defaultCellSize{20};

std::size_t randomIndex(std::size_t count) {
    return QRandomGenerator::global()->bounded(static_cast<quint32>(count));
}

} // namespace

SnakeWidget::SnakeWidget(QWidget* parent)
    : SnakeWidget(snake::Game{fieldColumns, fieldRows, randomIndex}, parent) {}

SnakeWidget::SnakeWidget(snake::Game game, QWidget* parent) : QWidget{parent}, m_game{std::move(game)} {
    setMinimumSize(m_game.columns() * minCellSize, m_game.rows() * minCellSize);
    setFocusPolicy(Qt::StrongFocus);

    m_timer.setInterval(stepDelay);
    connect(&m_timer, &QTimer::timeout, this, &SnakeWidget::advance);
}

QSize SnakeWidget::sizeHint() const {
    return {m_game.columns() * defaultCellSize, m_game.rows() * defaultCellSize};
}

int SnakeWidget::cellSize() const {
    return std::min(width() / m_game.columns(), height() / m_game.rows());
}

QRect SnakeWidget::fieldRect() const {
    QRect field{0, 0, m_game.columns() * cellSize(), m_game.rows() * cellSize()};
    field.moveCenter(rect().center());
    return field;
}

QRect SnakeWidget::cellRect(const snake::Cell& cell) const {
    const int size = cellSize();
    const QPoint offset{cell.x * size, cell.y * size};
    return {fieldRect().topLeft() + offset, QSize{size, size}};
}

void SnakeWidget::startGame() {
    m_game.start();
    refresh();
}

void SnakeWidget::togglePause() {
    if (m_game.state() == snake::State::Paused) {
        m_game.start();
    } else {
        m_game.pause();
    }
    refresh();
}

void SnakeWidget::stopGame() {
    m_game.stop();
    refresh();
}

void SnakeWidget::advance() {
    m_game.step();
    refresh();
}

void SnakeWidget::refresh() {
    if (m_game.state() != snake::State::Running) {
        m_timer.stop();
    } else if (!m_timer.isActive()) {
        m_timer.start();
    }

    emit appleCounterChanged(m_game.applesEaten());
    emit snakeSizeChanged(static_cast<int>(m_game.snake().size()));
    update();
}

void SnakeWidget::keyPressEvent(QKeyEvent* event) {
    switch (event->key()) {
    case Qt::Key_Left:
        m_game.turn(snake::Direction::Left);
        break;
    case Qt::Key_Right:
        m_game.turn(snake::Direction::Right);
        break;
    case Qt::Key_Up:
        m_game.turn(snake::Direction::Up);
        break;
    case Qt::Key_Down:
        m_game.turn(snake::Direction::Down);
        break;
    default:
        QWidget::keyPressEvent(event);
    }
}

void SnakeWidget::focusOutEvent(QFocusEvent* event) {
    // Another window or a dialog is in front, so the player does not see or control the snake.
    if (event->reason() == Qt::ActiveWindowFocusReason) {
        m_game.pause();
        refresh();
    }
    QWidget::focusOutEvent(event);
}

void SnakeWidget::paintEvent(QPaintEvent* /*event*/) {
    QPainter painter{this};
    painter.fillRect(rect(), Qt::darkGray);
    painter.fillRect(fieldRect(), Qt::black);

    if (const auto& apple = m_game.apple()) {
        painter.drawImage(cellRect(*apple), m_appleImage);
    }
    // From the tail to the head, so that the head is on top.
    const auto& cells = m_game.snake();
    for (auto cell = cells.crbegin(); cell != cells.crend(); ++cell) {
        painter.drawImage(cellRect(*cell), std::next(cell) == cells.crend() ? m_headImage : m_bodyImage);
    }

    drawMessage(painter);
}

void SnakeWidget::drawMessage(QPainter& painter) {
    QString message;
    switch (m_game.state()) {
    case snake::State::Running:
        return;
    case snake::State::Ready:
        message = tr("Press Enter to start");
        break;
    case snake::State::Paused:
        message = tr("Paused\nPress Space to go on");
        break;
    case snake::State::GameOver:
        message = tr("Game over!!!\nPress Enter to play again");
        break;
    case snake::State::Won:
        message = tr("You win!!!\nPress Enter to play again");
        break;
    }

    // Dim the field, so that the text is easy to read over the snake.
    painter.fillRect(rect(), QColor{0, 0, 0, 160});
    QFont font{"Courier", 15, QFont::DemiBold};
    font.setStyleHint(QFont::Monospace);
    painter.setFont(font);
    painter.setPen(Qt::white);
    painter.drawText(rect(), Qt::AlignCenter, message);
}
