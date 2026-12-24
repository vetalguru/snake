#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

class QAction;
class QLabel;
class SnakeWidget;

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);

private:
    void aboutDialog();
    void initActions();
    void initConnections();
    void initMainMenu();
    void initToolBar();
    void initStatusBar();

    SnakeWidget* m_snakeWidget;

    // Actions
    QAction* m_startGameAction;
    QAction* m_pauseGameAction;
    QAction* m_stopGameAction;
    QAction* m_exitAction;
    QAction* m_aboutQtAction;
    QAction* m_aboutAction;

    // StatusBar labels
    QLabel* m_appleCounterLabel;
    QLabel* m_snakeLengthLabel;
};

#endif // MAINWINDOW_H
