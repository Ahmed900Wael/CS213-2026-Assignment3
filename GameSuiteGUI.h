#pragma once

#include <QMainWindow>
#include <QWidget>
#include <QPushButton>
#include <QLabel>
#include <QComboBox>
#include <QLineEdit>
#include <QGridLayout>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QStackedWidget>
#include <QTimer>
#include <QListWidget>
#include <memory>
#include <vector>

#include "BoardGame_Framework.h"

struct GameMeta
{
    int id;
    QString title;
    QString subtitle;
    QString badge;
    QString accentColor;
    int rows;
    int cols;
    bool isFourInARow;
    bool isWordXO;
    bool isMoving4x4;
    bool isMemory;
    bool isUltimate;
};

class GameSuiteGUI : public QMainWindow
{
    Q_OBJECT

public:
    explicit GameSuiteGUI(QWidget *parent = nullptr);
    ~GameSuiteGUI() override = default;

private slots:
    void selectGame(int index);
    void startGame();
    void returnToMenu();
    void restartGame();
    void onCellClicked(int r, int c);
    void performAIMove();

private:
    void setupUI();
    void applyGlobalTheme();
    QWidget *createMenuPage();
    QWidget *createGamePage();
    void buildBoardGrid(const GameMeta &meta);
    void refreshBoardUI();
    void updateStatusBanner(const QString &text, const QString &colorHex = "#e2e8f0");
    void endGame(const QString &message);
    void switchTurn();
    bool checkGameOver();

    // Backend Framework State
    std::shared_ptr<bgf::Board<char>> currentBoard;
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    int activePlayerIdx = 0;
    int selectedGameIdx = 0;
    bool gameOver = false;
    bool isWaitingAI = false;

    // For 4x4 Moving XO (two-step selection)
    int moveSrcRow = -1;
    int moveSrcCol = -1;

    // Game catalog
    std::vector<GameMeta> games;

    // UI Widgets
    QStackedWidget *stackedWidget = nullptr;
    QWidget *menuPage = nullptr;
    QWidget *gamePage = nullptr;

    // Setup / Menu controls
    QLabel *setupTitle = nullptr;
    QLabel *setupSubtitle = nullptr;
    QLineEdit *p1NameEdit = nullptr;
    QComboBox *p1TypeCombo = nullptr;
    QLineEdit *p2NameEdit = nullptr;
    QComboBox *p2TypeCombo = nullptr;
    QPushButton *btnStart = nullptr;

    // Active Game controls
    QLabel *gameHeaderTitle = nullptr;
    QLabel *statusBanner = nullptr;
    QLabel *scoreLabel = nullptr;
    QWidget *boardContainer = nullptr;
    QGridLayout *boardGrid = nullptr;
    std::vector<std::vector<QPushButton *>> cellButtons;
    QListWidget *moveLog = nullptr;
    QPushButton *btnRestart = nullptr;
    QPushButton *btnBack = nullptr;

    QTimer *aiTimer = nullptr;
};