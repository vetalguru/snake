#include "mainwindow.h"

#include <QAction>
#include <QApplication>
#include <QIcon>
#include <QLabel>
#include <QMenu>
#include <QMenuBar>
#include <QMessageBox>
#include <QStatusBar>
#include <QToolBar>

#include "snakewidget.h"

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow{parent}, m_snakeWidget{new SnakeWidget{this}},
      m_startGameAction{new QAction{QIcon::fromTheme("media-playback-start"), tr("&Start"), this}},
      m_pauseGameAction{new QAction{QIcon::fromTheme("media-playback-pause"), tr("&Pause"), this}},
      m_stopGameAction{new QAction{QIcon::fromTheme("media-playback-stop"), tr("S&top"), this}},
      m_exitAction{new QAction{QIcon::fromTheme("application-exit"), tr("&Exit"), this}},
      m_aboutQtAction{new QAction{QIcon::fromTheme("help-about"), tr("About &Qt ..."), this}},
      m_aboutAction{new QAction{QIcon::fromTheme("help-about"), tr("&About ..."), this}},
      m_appleCounterLabel{new QLabel{QString::number(0), this}},
      m_snakeLengthLabel{new QLabel{QString::number(0), this}} {
    setWindowTitle(tr("Snake"));
    setCentralWidget(m_snakeWidget);
    initActions();
    initConnections();
    initMainMenu();
    initToolBar();
    initStatusBar();
    m_snakeWidget->setFocus();
}

void MainWindow::aboutDialog() {
    QMessageBox::about(this, tr("About Snake"),
                       tr("Snake %1\n\n"
                          "Turn the snake with the arrow keys and eat the apples. Every apple makes the "
                          "snake one segment longer and the score one point higher.\n\n"
                          "The game is over when the snake bumps into the edge of the field or into "
                          "itself. You win when the snake fills the whole field.")
                           .arg(QStringLiteral(SNAKE_VERSION)));
}

void MainWindow::initActions() {
    m_startGameAction->setShortcuts({Qt::Key_Return, Qt::Key_Enter});
    m_pauseGameAction->setShortcut(Qt::Key_Space);
    m_stopGameAction->setShortcut(Qt::Key_Escape);
    m_exitAction->setShortcut(QKeySequence{"Ctrl+Q"});
}

void MainWindow::initConnections() {
    connect(m_startGameAction, &QAction::triggered, m_snakeWidget, &SnakeWidget::startGame);
    connect(m_pauseGameAction, &QAction::triggered, m_snakeWidget, &SnakeWidget::togglePause);
    connect(m_stopGameAction, &QAction::triggered, m_snakeWidget, &SnakeWidget::stopGame);
    connect(m_exitAction, &QAction::triggered, this, &QWidget::close);
    connect(m_aboutQtAction, &QAction::triggered, qApp, &QApplication::aboutQt);
    connect(m_aboutAction, &QAction::triggered, this, &MainWindow::aboutDialog);

    connect(m_snakeWidget, &SnakeWidget::appleCounterChanged, m_appleCounterLabel,
            qOverload<int>(&QLabel::setNum));
    connect(m_snakeWidget, &SnakeWidget::snakeSizeChanged, m_snakeLengthLabel,
            qOverload<int>(&QLabel::setNum));
}

void MainWindow::initMainMenu() {
    QMenu* fileMenu = menuBar()->addMenu(tr("&File"));
    fileMenu->addAction(m_exitAction);

    QMenu* gameMenu = menuBar()->addMenu(tr("&Game"));
    gameMenu->addAction(m_startGameAction);
    gameMenu->addAction(m_pauseGameAction);
    gameMenu->addAction(m_stopGameAction);

    QMenu* aboutMenu = menuBar()->addMenu(tr("&Help"));
    aboutMenu->addAction(m_aboutQtAction);
    aboutMenu->addAction(m_aboutAction);
}

void MainWindow::initToolBar() {
    auto* toolBar = new QToolBar{this};
    toolBar->addAction(m_startGameAction);
    toolBar->addAction(m_pauseGameAction);
    toolBar->addAction(m_stopGameAction);
    toolBar->addAction(m_exitAction);
    toolBar->addAction(m_aboutAction);
    toolBar->setMovable(false);
    addToolBar(toolBar);
}

void MainWindow::initStatusBar() {
    statusBar()->addPermanentWidget(new QLabel{tr("Apple number: "), this});
    statusBar()->addPermanentWidget(m_appleCounterLabel);
    statusBar()->addPermanentWidget(new QLabel{tr("| Snake size: "), this});
    statusBar()->addPermanentWidget(m_snakeLengthLabel);
}
