#include "GameSuiteGUI.h"

#include "XO_Game.h"
#include "SUS_Game.h"
#include "FourInARow.h"
#include "FiveByFive_XO.h"
#include "Word_XO.h"
#include "Misere_XO.h"
#include "Diamond_XO.h"
#include "FourByFour_XO.h"
#include "Pyramid_XO.h"
#include "Obstacle_XO_Game.h"
#include "Memory_XO.h"
#include "Ultimate_XO.h"

#include <QInputDialog>
#include <QScrollArea>
#include <QFrame>
#include <QFont>
#include <cstdlib>
#include <ctime>

GameSuiteGUI::GameSuiteGUI(QWidget *parent)
    : QMainWindow(parent)
{
    std::srand(static_cast<unsigned>(std::time(nullptr)));

    games = {
        {0, "Classic XO", "Standard 3×3 Tic-Tac-Toe", "CLASSIC", "#41b0ea", 3, 3, false, false, false, false, false},
        {1, "#1 SUS", "Form S-U-S sequences on 3×3 for points", "SCORE", "#7a7ec2", 3, 3, false, false, false, false, false},
        {2, "#2 Four-in-a-Row", "Gravity Connect Four on a 6×7 grid", "GRAVITY", "#f9c92a", 6, 7, true, false, false, false, false},
        {3, "#3 5×5 XO", "Most 3-in-a-row sequences after 24 moves", "SCORE", "#41b0ea", 5, 5, false, false, false, false, false},
        {4, "#4 Word XO", "Form valid 3-letter words from dic.txt", "WORD", "#f05677", 3, 3, false, true, false, false, false},
        {5, "#5 Misère XO", "Reverse rules — avoid 3 in a row!", "REVERSE", "#f05677", 3, 3, false, false, false, false, false},
        {6, "#6 Diamond XO", "5×5 diamond mask board challenge", "MASK", "#41b0ea", 5, 5, false, false, false, false, false},
        {7, "#7 4×4 Moving XO", "Slide existing tokens to align 3", "TACTICS", "#f9c92a", 4, 4, false, false, true, false, false},
        {8, "#8 Pyramid XO", "3-row pyramid layout (1-3-5 cells)", "MASK", "#7a7ec2", 3, 5, false, false, false, false, false},
        {9, "#10 Obstacles XO", "6×6 grid with dynamic random obstacles", "CHAOS", "#f05677", 6, 6, false, false, false, false, false},
        {10, "#12 Ultimate XO", "9×9 meta-board of nine 3×3 sub-boards", "META", "#41b0ea", 9, 9, false, false, false, false, true},
        {11, "#13 Memory XO", "Marks hide after placement — remember!", "MEMORY", "#7a7ec2", 3, 3, false, false, false, true, false}};

    aiTimer = new QTimer(this);
    aiTimer->setSingleShot(true);
    connect(aiTimer, &QTimer::timeout, this, &GameSuiteGUI::performAIMove);

    setupUI();
    applyGlobalTheme();
    selectGame(0);
}

void GameSuiteGUI::applyGlobalTheme()
{
    setStyleSheet(R"(
        QMainWindow, QWidget#rootWidget {
            background: qlineargradient(x1:0, y1:0, x2:0.4, y2:1,
                stop:0 #2d2b57, stop:0.55 #4d3b75, stop:1 #b0466c);
            color: #ffffff;
            font-family: 'Segoe UI', 'Nunito', 'Inter', sans-serif;
        }
        QFrame#panelCard {
            background-color: rgba(255, 255, 255, 0.10);
            border: 2px solid rgba(255, 255, 255, 0.18);
            border-radius: 22px;
        }
        QFrame#boardFrame {
            background-color: #ffffff;
            border: 4px solid rgba(255, 255, 255, 0.85);
            border-radius: 22px;
        }
        QFrame#setupCard {
            background-color: rgba(45, 43, 87, 0.72);
            border: 2px solid rgba(255, 255, 255, 0.22);
            border-radius: 24px;
        }
        QPushButton#pillBlue {
            background-color: #41b0ea;
            color: #ffffff;
            border: none;
            border-bottom: 4px solid #2b8bc0;
            border-radius: 16px;
            padding: 13px 22px;
            font-size: 16px;
            font-weight: 800;
            letter-spacing: 1px;
        }
        QPushButton#pillBlue:hover { background-color: #54bdf2; }
        QPushButton#pillPink {
            background-color: #f05677;
            color: #ffffff;
            border: none;
            border-bottom: 4px solid #c93a59;
            border-radius: 16px;
            padding: 12px 22px;
            font-size: 15px;
            font-weight: 800;
            letter-spacing: 1px;
        }
        QPushButton#pillPink:hover { background-color: #f56d8a; }
        QPushButton#pillLavender {
            background-color: #7a7ec2;
            color: #ffffff;
            border: none;
            border-bottom: 4px solid #5c60a3;
            border-radius: 16px;
            padding: 12px 22px;
            font-size: 15px;
            font-weight: 800;
            letter-spacing: 1px;
        }
        QPushButton#pillLavender:hover { background-color: #8c90cf; }
        QPushButton#pillYellow {
            background-color: #f9c92a;
            color: #ffffff;
            border: none;
            border-bottom: 4px solid #d4a615;
            border-radius: 16px;
            padding: 12px 22px;
            font-size: 15px;
            font-weight: 800;
            letter-spacing: 1px;
        }
        QPushButton#pillYellow:hover { background-color: #ffd447; }
        QPushButton#iconCircleBtn {
            background-color: rgba(255, 255, 255, 0.16);
            color: #ffffff;
            border: 2px solid rgba(255, 255, 255, 0.35);
            border-radius: 20px;
            font-size: 16px;
            font-weight: 800;
            padding: 6px 14px;
        }
        QPushButton#iconCircleBtn:hover {
            background-color: rgba(255, 255, 255, 0.28);
        }
        QLineEdit, QComboBox {
            background-color: rgba(255, 255, 255, 0.92);
            color: #2d2b57;
            border: 2px solid transparent;
            border-radius: 12px;
            padding: 8px 12px;
            font-size: 14px;
            font-weight: 700;
        }
        QComboBox QAbstractItemView {
            background-color: #2d2b57;
            color: #ffffff;
            selection-background-color: #41b0ea;
        }
        QListWidget {
            background-color: rgba(24, 22, 51, 0.55);
            border: 1px solid rgba(255, 255, 255, 0.15);
            border-radius: 14px;
            color: #f1f5f9;
            font-family: 'Consolas', monospace;
            font-size: 12px;
            padding: 6px;
        }
        QScrollArea { border: none; background: transparent; }
    )");
}

void GameSuiteGUI::setupUI()
{
    setWindowTitle("XO TO — FCAI-CU CS213 Arcade Suite");
    resize(1160, 820);

    auto *root = new QWidget(this);
    root->setObjectName("rootWidget");
    auto *rootLayout = new QVBoxLayout(root);
    rootLayout->setContentsMargins(0, 0, 0, 0);

    stackedWidget = new QStackedWidget(root);
    menuPage = createMenuPage();
    gamePage = createGamePage();

    stackedWidget->addWidget(menuPage);
    stackedWidget->addWidget(gamePage);

    rootLayout->addWidget(stackedWidget);
    setCentralWidget(root);
}

QWidget *GameSuiteGUI::createMenuPage()
{
    auto *page = new QWidget();
    auto *outer = new QHBoxLayout(page);
    outer->setContentsMargins(36, 30, 36, 30);
    outer->setSpacing(28);

    // LEFT COLUMN: Game Selector Grid
    auto *leftCol = new QVBoxLayout();
    leftCol->setSpacing(14);

    // Bold XO / TO Logo matching reference
    auto *logoLabel = new QLabel(
        "<div style='line-height: 85%; font-weight: 900; font-size: 46px;'>"
        "<span style='color:#f05677;'>X</span><span style='color:#ffffff;'>O</span><br>"
        "<span style='color:#ffffff;'>T</span><span style='color:#41b0ea;'>O</span>"
        "</div>");
    logoLabel->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    auto *subTitle = new QLabel("FCAI-CU CS213  •  12 Arcade Games");
    subTitle->setStyleSheet("font-size: 13px; font-weight: 700; color: rgba(255,255,255,0.80);");
    leftCol->addWidget(logoLabel);
    leftCol->addWidget(subTitle);

    auto *scroll = new QScrollArea();
    scroll->setWidgetResizable(true);
    auto *gridHolder = new QWidget();
    gridHolder->setStyleSheet("background: transparent;");
    auto *grid = new QGridLayout(gridHolder);
    grid->setSpacing(12);

    for (size_t i = 0; i < games.size(); ++i)
    {
        const auto &g = games[i];
        auto *btn = new QPushButton(QString("%1\n%2").arg(g.title, g.subtitle));
        btn->setCursor(Qt::PointingHandCursor);
        btn->setMinimumHeight(74);
        btn->setStyleSheet(QString(
                               "QPushButton {"
                               "  background-color: rgba(255,255,255,0.14);"
                               "  border: 2px solid rgba(255,255,255,0.20);"
                               "  border-left: 6px solid %1;"
                               "  border-radius: 16px;"
                               "  color: #ffffff;"
                               "  padding: 10px 14px;"
                               "  text-align: left;"
                               "  font-size: 13px;"
                               "  font-weight: 700;"
                               "}"
                               "QPushButton:hover {"
                               "  background-color: rgba(255,255,255,0.26);"
                               "  border-color: %1;"
                               "}")
                               .arg(g.accentColor));

        connect(btn, &QPushButton::clicked, this, [this, i]()
                { selectGame(static_cast<int>(i)); });
        grid->addWidget(btn, static_cast<int>(i / 2), static_cast<int>(i % 2));
    }

    scroll->setWidget(gridHolder);
    leftCol->addWidget(scroll, 1);
    outer->addLayout(leftCol, 3);

    // RIGHT COLUMN: Reference-style Pill Action Menu Card
    auto *setupCard = new QFrame();
    setupCard->setObjectName("setupCard");
    setupCard->setMinimumWidth(330);
    auto *sLayout = new QVBoxLayout(setupCard);
    sLayout->setContentsMargins(26, 26, 26, 26);
    sLayout->setSpacing(12);

    auto *goalBadge = new QLabel("🏆  SELECTED GAME");
    goalBadge->setAlignment(Qt::AlignCenter);
    goalBadge->setStyleSheet(
        "background-color: #f9c92a; color: #2d2b57; font-size: 11px;"
        "font-weight: 900; border-radius: 10px; padding: 5px 12px;");
    sLayout->addWidget(goalBadge, 0, Qt::AlignCenter);

    setupTitle = new QLabel("Classic XO");
    setupTitle->setAlignment(Qt::AlignCenter);
    setupTitle->setStyleSheet("font-size: 24px; font-weight: 900; color: #ffffff;");
    setupSubtitle = new QLabel("Standard 3×3 Tic-Tac-Toe");
    setupSubtitle->setAlignment(Qt::AlignCenter);
    setupSubtitle->setWordWrap(true);
    setupSubtitle->setStyleSheet("font-size: 13px; color: rgba(255,255,255,0.80);");
    sLayout->addWidget(setupTitle);
    sLayout->addWidget(setupSubtitle);
    sLayout->addSpacing(8);

    // Player inputs
    auto *p1Lbl = new QLabel("PLAYER 1  (X / S)");
    p1Lbl->setStyleSheet("font-size: 11px; font-weight: 800; color: #f05677;");
    p1NameEdit = new QLineEdit("Rudy");
    p1TypeCombo = new QComboBox();
    p1TypeCombo->addItems({"Human", "Random Computer"});
    sLayout->addWidget(p1Lbl);
    sLayout->addWidget(p1NameEdit);
    sLayout->addWidget(p1TypeCombo);

    auto *p2Lbl = new QLabel("PLAYER 2  (O / U)");
    p2Lbl->setStyleSheet("font-size: 11px; font-weight: 800; color: #41b0ea;");
    p2NameEdit = new QLineEdit("Hady");
    p2TypeCombo = new QComboBox();
    p2TypeCombo->addItems({"Human", "Random Computer"});
    sLayout->addWidget(p2Lbl);
    sLayout->addWidget(p2NameEdit);
    sLayout->addWidget(p2TypeCombo);

    sLayout->addStretch();

    // Stacked Arcade Pill Buttons matching reference image
    btnStart = new QPushButton("NEW GAME");
    btnStart->setObjectName("pillBlue");
    btnStart->setCursor(Qt::PointingHandCursor);
    connect(btnStart, &QPushButton::clicked, this, &GameSuiteGUI::startGame);

    auto *btnMulti = new QPushButton("MULTIPLAYER");
    btnMulti->setObjectName("pillPink");
    btnMulti->setCursor(Qt::PointingHandCursor);
    connect(btnMulti, &QPushButton::clicked, this, [this]()
            {
        p1TypeCombo->setCurrentIndex(0);
        p2TypeCombo->setCurrentIndex(0);
        startGame(); });

    auto *btnDemo = new QPushButton("DEMO (AI vs AI)");
    btnDemo->setObjectName("pillYellow");
    btnDemo->setCursor(Qt::PointingHandCursor);
    connect(btnDemo, &QPushButton::clicked, this, [this]()
            {
        p1TypeCombo->setCurrentIndex(1);
        p2TypeCombo->setCurrentIndex(1);
        startGame(); });

    sLayout->addWidget(btnStart);
    sLayout->addWidget(btnMulti);
    sLayout->addWidget(btnDemo);

    outer->addWidget(setupCard, 2);
    return page;
}

QWidget *GameSuiteGUI::createGamePage()
{
    auto *page = new QWidget();
    auto *outer = new QVBoxLayout(page);
    outer->setContentsMargins(26, 20, 26, 22);
    outer->setSpacing(14);

    // Top Navigation Bar (Back  |  Trophy Header  |  Restart)
    auto *topBar = new QHBoxLayout();
    btnBack = new QPushButton("←  Menu");
    btnBack->setObjectName("iconCircleBtn");
    btnBack->setCursor(Qt::PointingHandCursor);
    connect(btnBack, &QPushButton::clicked, this, &GameSuiteGUI::returnToMenu);

    gameHeaderTitle = new QLabel("🏆  Classic XO");
    gameHeaderTitle->setAlignment(Qt::AlignCenter);
    gameHeaderTitle->setStyleSheet("font-size: 22px; font-weight: 900; color: #ffffff;");

    btnRestart = new QPushButton("↻  Restart");
    btnRestart->setObjectName("iconCircleBtn");
    btnRestart->setCursor(Qt::PointingHandCursor);
    connect(btnRestart, &QPushButton::clicked, this, &GameSuiteGUI::restartGame);

    topBar->addWidget(btnBack);
    topBar->addStretch();
    topBar->addWidget(gameHeaderTitle);
    topBar->addStretch();
    topBar->addWidget(btnRestart);
    outer->addLayout(topBar);

    // Avatar & Goal Status Row
    auto *avatarRow = new QHBoxLayout();
    avatarRow->setSpacing(20);
    statusBanner = new QLabel("Turn: Player 1");
    statusBanner->setAlignment(Qt::AlignCenter);
    statusBanner->setStyleSheet(
        "background-color: rgba(255,255,255,0.16); border: 2px solid #f9c92a;"
        "border-radius: 16px; padding: 10px 24px; font-size: 16px; font-weight: 800; color: #ffffff;");
    avatarRow->addStretch();
    avatarRow->addWidget(statusBanner);
    avatarRow->addStretch();
    outer->addLayout(avatarRow);

    // Main Arena: Checkerboard Frame + Side History Panel
    auto *arena = new QHBoxLayout();
    arena->setSpacing(22);

    auto *boardFrame = new QFrame();
    boardFrame->setObjectName("boardFrame");
    auto *bfLayout = new QVBoxLayout(boardFrame);
    bfLayout->setContentsMargins(16, 16, 16, 16);
    bfLayout->setAlignment(Qt::AlignCenter);

    boardContainer = new QWidget();
    boardContainer->setStyleSheet("background: transparent;");
    boardGrid = new QGridLayout(boardContainer);
    boardGrid->setSpacing(6);
    boardGrid->setAlignment(Qt::AlignCenter);
    bfLayout->addWidget(boardContainer, 1, Qt::AlignCenter);

    arena->addWidget(boardFrame, 3);

    // Side HUD Card
    auto *hudCard = new QFrame();
    hudCard->setObjectName("panelCard");
    auto *hudLayout = new QVBoxLayout(hudCard);
    hudLayout->setContentsMargins(18, 18, 18, 18);
    hudLayout->setSpacing(10);

    auto *scoreHeader = new QLabel("SCORE & MOVES");
    scoreHeader->setStyleSheet("font-size: 11px; font-weight: 800; color: #f9c92a; letter-spacing: 1.4px;");
    scoreLabel = new QLabel("0 Moves");
    scoreLabel->setAlignment(Qt::AlignCenter);
    scoreLabel->setWordWrap(true);
    scoreLabel->setStyleSheet(
        "background-color: #f05677; color: #ffffff; font-size: 16px; font-weight: 900;"
        "border-radius: 14px; padding: 10px;");

    auto *logHeader = new QLabel("MOVE HISTORY");
    logHeader->setStyleSheet("font-size: 11px; font-weight: 800; color: rgba(255,255,255,0.75); letter-spacing: 1.4px;");
    moveLog = new QListWidget();

    hudLayout->addWidget(scoreHeader);
    hudLayout->addWidget(scoreLabel);
    hudLayout->addSpacing(6);
    hudLayout->addWidget(logHeader);
    hudLayout->addWidget(moveLog, 1);

    arena->addWidget(hudCard, 1);
    outer->addLayout(arena, 1);

    return page;
}

void GameSuiteGUI::selectGame(int index)
{
    selectedGameIdx = index;
    const auto &g = games[index];
    setupTitle->setText(g.title);
    setupSubtitle->setText(g.subtitle);
}

void GameSuiteGUI::startGame()
{
    const auto &meta = games[selectedGameIdx];
    aiTimer->stop();
    gameOver = false;
    isWaitingAI = false;
    activePlayerIdx = 0;
    moveSrcRow = -1;
    moveSrcCol = -1;
    moveLog->clear();

    char sym1 = (meta.id == 1) ? 'S' : 'X';
    char sym2 = (meta.id == 1) ? 'U' : 'O';

    std::string n1 = p1NameEdit->text().trimmed().isEmpty() ? "Player 1" : p1NameEdit->text().trimmed().toStdString();
    std::string n2 = p2NameEdit->text().trimmed().isEmpty() ? "Player 2" : p2NameEdit->text().trimmed().toStdString();

    auto t1 = (p1TypeCombo->currentIndex() == 0) ? bgf::PlayerType::HUMAN : bgf::PlayerType::RANDOM;
    auto t2 = (p2TypeCombo->currentIndex() == 0) ? bgf::PlayerType::HUMAN : bgf::PlayerType::RANDOM;

    players[0] = (t1 == bgf::PlayerType::HUMAN)
                     ? std::make_shared<bgf::Player<char>>(n1, sym1, t1)
                     : std::make_shared<bgf::RandomPlayer<char>>(n1, sym1);

    players[1] = (t2 == bgf::PlayerType::HUMAN)
                     ? std::make_shared<bgf::Player<char>>(n2, sym2, t2)
                     : std::make_shared<bgf::RandomPlayer<char>>(n2, sym2);

    switch (meta.id)
    {
    case 0:
        currentBoard = std::make_shared<XOBoard>();
        break;
    case 1:
        currentBoard = std::make_shared<SUSBoard>();
        break;
    case 2:
        currentBoard = std::make_shared<FourInARowBoard>();
        break;
    case 3:
        currentBoard = std::make_shared<TicTacToe5x5Board>();
        break;
    case 4:
        currentBoard = std::make_shared<WordTicTacToeBoard>("dic.txt");
        break;
    case 5:
        currentBoard = std::make_shared<MisereBoard>();
        break;
    case 6:
        currentBoard = std::make_shared<DiamondBoard>();
        break;
    case 7:
        currentBoard = std::make_shared<_4x4_Board>();
        break;
    case 8:
        currentBoard = std::make_shared<pyramidBoard>();
        break;
    case 9:
        currentBoard = std::make_shared<ObstacleXOBoard>();
        break;
    case 10:
        currentBoard = std::make_shared<UltimateBoard>(9, 9, players);
        break;
    case 11:
        currentBoard = std::make_shared<Memory_board>();
        break;
    default:
        currentBoard = std::make_shared<XOBoard>();
        break;
    }

    gameHeaderTitle->setText(QString("🏆  %1").arg(meta.title));
    buildBoardGrid(meta);
    refreshBoardUI();

    moveLog->addItem(QString("Started %1").arg(meta.title));
    updateStatusBanner(
        QString("Turn: %1 (%2)").arg(QString::fromStdString(players[0]->get_name()), QChar(players[0]->get_symbol())),
        "#f05677");

    stackedWidget->setCurrentWidget(gamePage);

    if (players[0]->get_type() == bgf::PlayerType::RANDOM)
    {
        isWaitingAI = true;
        aiTimer->start(450);
    }
}

void GameSuiteGUI::returnToMenu()
{
    aiTimer->stop();
    stackedWidget->setCurrentWidget(menuPage);
}

void GameSuiteGUI::restartGame()
{
    startGame();
}

void GameSuiteGUI::buildBoardGrid(const GameMeta &meta)
{
    while (QLayoutItem *item = boardGrid->takeAt(0))
    {
        if (QWidget *w = item->widget())
            w->deleteLater();
        delete item;
    }
    cellButtons.clear();

    int rows = currentBoard->get_rows();
    int cols = currentBoard->get_columns();
    cellButtons.resize(rows, std::vector<QPushButton *>(cols, nullptr));

    int cellSize = 112;
    int fontSize = 42;
    if (meta.isUltimate || rows >= 9)
    {
        cellSize = 52;
        fontSize = 20;
    }
    else if (rows >= 6 || cols >= 7)
    {
        cellSize = 72;
        fontSize = 28;
    }
    else if (rows >= 5)
    {
        cellSize = 84;
        fontSize = 32;
    }
    else if (rows == 4)
    {
        cellSize = 98;
        fontSize = 36;
    }

    for (int r = 0; r < rows; ++r)
    {
        for (int c = 0; c < cols; ++c)
        {
            auto *btn = new QPushButton("");
            btn->setFixedSize(cellSize, cellSize);
            btn->setCursor(Qt::PointingHandCursor);
            btn->setProperty("fontSize", fontSize);

            connect(btn, &QPushButton::clicked, this, [this, r, c]()
                    { onCellClicked(r, c); });

            boardGrid->addWidget(btn, r, c);
            cellButtons[r][c] = btn;
        }
    }
}

void GameSuiteGUI::refreshBoardUI()
{
    if (!currentBoard)
        return;
    const auto &meta = games[selectedGameIdx];
    auto matrix = currentBoard->get_board_matrix();
    int rows = currentBoard->get_rows();
    int cols = currentBoard->get_columns();

    for (int r = 0; r < rows; ++r)
    {
        for (int c = 0; c < cols; ++c)
        {
            QPushButton *btn = cellButtons[r][c];
            char ch = matrix[r][c];
            int fSize = btn->property("fontSize").toInt();

            if (ch == '#')
            {
                btn->setText("");
                btn->setEnabled(false);
                btn->setStyleSheet("background: transparent; border: none;");
                continue;
            }

            // Checkerboard alternating colors matching reference image
            QString bgColor = ((r + c) % 2 == 0) ? "#e2e2f6" : "#ffffff";
            QString textColor = "#2d2b57";
            QString borderColor = "transparent";

            QString displayChar = (ch == ' ' || ch == '\0') ? "" : QString(QChar(ch));
            if (meta.isMemory && !gameOver && (ch == 'X' || ch == 'O'))
            {
                displayChar = "?";
            }

            if (displayChar == "X" || displayChar == "S")
            {
                textColor = "#f05677"; // Coral-red X
            }
            else if (displayChar == "O" || displayChar == "U")
            {
                textColor = "#41b0ea"; // Sky-blue O
            }
            else if (displayChar == "?")
            {
                textColor = "#7a7ec2";
            }
            else if (ch == 'B' || ch == '*')
            {
                bgColor = "#4d3b75";
                textColor = "#ffffff";
            }

            if (moveSrcRow == r && moveSrcCol == c)
            {
                borderColor = "#f9c92a";
            }

            btn->setEnabled(!gameOver);
            btn->setText(displayChar);
            btn->setStyleSheet(QString(
                                   "QPushButton {"
                                   "  background-color: %1;"
                                   "  color: %2;"
                                   "  border: 3px solid %3;"
                                   "  border-radius: 10px;"
                                   "  font-size: %4px;"
                                   "  font-weight: 900;"
                                   "}"
                                   "QPushButton:hover {"
                                   "  border: 3px solid #41b0ea;"
                                   "}")
                                   .arg(bgColor, textColor, borderColor)
                                   .arg(fSize));
        }
    }

    if (meta.id == 1)
    {
        auto sus = std::dynamic_pointer_cast<SUSBoard>(currentBoard);
        if (sus)
        {
            scoreLabel->setText(QString("S: %1  |  U: %2").arg(sus->get_score_S()).arg(sus->get_score_U()));
        }
    }
    else if (meta.id == 3)
    {
        auto b5 = std::dynamic_pointer_cast<TicTacToe5x5Board>(currentBoard);
        if (b5)
        {
            scoreLabel->setText(QString("X: %1  |  O: %2")
                                    .arg(b5->count_sequences('X'))
                                    .arg(b5->count_sequences('O')));
        }
    }
    else
    {
        scoreLabel->setText(QString("🪙  %1 Moves").arg(currentBoard->get_n_moves()));
    }
}

void GameSuiteGUI::onCellClicked(int r, int c)
{
    if (gameOver || isWaitingAI || !currentBoard)
        return;
    const auto &meta = games[selectedGameIdx];
    auto active = players[activePlayerIdx];
    if (active->get_type() != bgf::PlayerType::HUMAN)
        return;

    char sym = active->get_symbol();

    if (meta.isWordXO)
    {
        bool ok = false;
        QString letter = QInputDialog::getText(this, "Word XO", "Enter a single letter (A–Z):", QLineEdit::Normal, "A", &ok);
        if (!ok || letter.trimmed().isEmpty())
            return;
        sym = letter.trimmed().at(0).toUpper().toLatin1();
    }

    bgf::Move<char> move(c, r, sym);
    bool valid = currentBoard->update_board(move);
    if (!valid && (meta.id == 3 || meta.id == 4))
    {
        valid = currentBoard->update_board(bgf::Move<char>(r, c, sym));
    }

    if (!valid)
    {
        updateStatusBanner("Invalid move — try another cell!", "#f9c92a");
        return;
    }

    moveLog->addItem(QString("%1 → (%2, %3) [%4]")
                         .arg(QString::fromStdString(active->get_name()))
                         .arg(r)
                         .arg(c)
                         .arg(QChar(sym)));
    moveLog->scrollToBottom();

    refreshBoardUI();
    if (!checkGameOver())
        switchTurn();
}

void GameSuiteGUI::performAIMove()
{
    isWaitingAI = false;
    if (gameOver || !currentBoard)
        return;

    auto active = players[activePlayerIdx];
    auto moves = currentBoard->get_valid_moves(active->get_symbol());
    if (moves.empty())
    {
        endGame("🤝  It's a Draw!");
        return;
    }

    int idx = std::rand() % static_cast<int>(moves.size());
    bgf::Move<char> chosen = moves[idx];
    if (currentBoard->update_board(chosen))
    {
        moveLog->addItem(QString("[AI] %1 → (%2, %3) [%4]")
                             .arg(QString::fromStdString(active->get_name()))
                             .arg(chosen.get_y())
                             .arg(chosen.get_x())
                             .arg(QChar(chosen.get_symbol())));
        moveLog->scrollToBottom();
    }

    refreshBoardUI();
    if (!checkGameOver())
        switchTurn();
}

void GameSuiteGUI::switchTurn()
{
    activePlayerIdx = 1 - activePlayerIdx;
    auto active = players[activePlayerIdx];
    QString color = (activePlayerIdx == 0) ? "#f05677" : "#41b0ea";
    updateStatusBanner(
        QString("Turn: %1 (%2)").arg(QString::fromStdString(active->get_name()), QChar(active->get_symbol())),
        color);

    if (active->get_type() == bgf::PlayerType::RANDOM)
    {
        isWaitingAI = true;
        aiTimer->start(450);
    }
}

bool GameSuiteGUI::checkGameOver()
{
    auto p0 = players[0];
    auto p1 = players[1];

    if (currentBoard->is_win(*p0))
    {
        endGame(QString("🏆  %1 (%2) Wins!").arg(QString::fromStdString(p0->get_name()), QChar(p0->get_symbol())));
        return true;
    }
    if (currentBoard->is_win(*p1))
    {
        endGame(QString("🏆  %1 (%2) Wins!").arg(QString::fromStdString(p1->get_name()), QChar(p1->get_symbol())));
        return true;
    }
    if (currentBoard->is_lose(*p0))
    {
        endGame(QString("🏆  %1 (%2) Wins!").arg(QString::fromStdString(p1->get_name()), QChar(p1->get_symbol())));
        return true;
    }
    if (currentBoard->is_lose(*p1))
    {
        endGame(QString("🏆  %1 (%2) Wins!").arg(QString::fromStdString(p0->get_name()), QChar(p0->get_symbol())));
        return true;
    }
    if (currentBoard->is_draw(*p0))
    {
        endGame("🤝  It's a Draw!");
        return true;
    }
    return false;
}

void GameSuiteGUI::endGame(const QString &message)
{
    gameOver = true;
    aiTimer->stop();
    updateStatusBanner(message, "#f9c92a");
    moveLog->addItem(message);
    refreshBoardUI();
}

void GameSuiteGUI::updateStatusBanner(const QString &text, const QString &colorHex)
{
    statusBanner->setText(text);
    statusBanner->setStyleSheet(QString(
                                    "background-color: rgba(255,255,255,0.16); border: 2px solid %1;"
                                    "border-radius: 16px; padding: 10px 24px; font-size: 16px; font-weight: 800; color: #ffffff;")
                                    .arg(colorHex));
}