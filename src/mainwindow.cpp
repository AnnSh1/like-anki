#include "mainwindow.h"
#include "qnamespace.h"

#include <QDir>
#include <QPushButton>
#include <QVariant>
#include <QLabel>
#include <QTimer>
#include <QTextEdit>
#include <QTableWidget>
#include <QLineEdit>
#include <QHeaderView>
#include <QScrollArea>
#include <QMessageBox>

#include "parser.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle("like-anki");
    setWindowIcon(QIcon(":/icons/icons/logo.png"));
    setFixedSize(900, 700);
    this->setStyleSheet("background-color: #d7e4f4;");

    parser_ = std::make_unique<Parser>();

    stackedWidget = new QStackedWidget(this);
    setCentralWidget(stackedWidget);

    createMenuPage();

    stackedWidget->setCurrentWidget(menuPage);
}

MainWindow::~MainWindow() {
    if (gameController_) {
        gameController_->SaveProgress();
    }
}

void MainWindow::onDeckButtonClick(QPushButton* button) {
    if (selectedButton) {
        selectedButton->setStyleSheet(
            "QPushButton {"
            "   background-color: #f2f4fc;"
            "   border: 1px solid #412ea5;"
            "   border-radius: 20px;"
            "   font-size: 15px;"
            "   font-weight: bold;"
            "   padding: 5px;"
            "   color: #412ea5;"
            "}"
        );
    }

    selectedButton = button;
    if (selectedButton) {
        selectedButton->setStyleSheet(
            "QPushButton {"
            "   background-color: #412ea5;"
            "   border-radius: 20px;"
            "   font-size:15px;"
            "   font-weight: bold;"
            "   padding: 5px;"
            "   color: white;"
            "}"
        );
    }
}

void MainWindow::refreshMenuPage() {
    selectedButton = nullptr;
    if (menuPage) {
        stackedWidget->removeWidget(menuPage);
        delete menuPage;
        menuPage = nullptr;
    }
    createMenuPage();

    stackedWidget->setCurrentWidget(menuPage);
}

void MainWindow::refreshGamePage() {
    if (gamePage) {
        stackedWidget->removeWidget(gamePage);
        delete gamePage;
        gamePage = nullptr;
    }
    createGamePage();
    if (gameController_) {
        UpdateWindow();
    }
    stackedWidget->setCurrentWidget(gamePage);
}

void MainWindow::createMenuPage() {
    menuPage = new QWidget();
    QVBoxLayout* mainLayout = new QVBoxLayout(menuPage);

    QScrollArea* scrollArea = new QScrollArea();
    scrollArea->setStyleSheet(
        "QScrollArea {"
        "   border: none;"
        "   border-radius: 8px;"
        "   background: #fafafa;"
        "}"
        "QScrollBar:vertical {"
        "   background: #e0e0e0;"
        "   width: 10px;"
        "   border-radius: 5px;"
        "}"
        "QScrollBar::handle:vertical {"
        "   background: #aaa;"
        "   border-radius: 5px;"
        "   min-height: 30px;"
        "}"
        "QScrollBar::handle:vertical:hover {"
        "   background: #777;"
        "}"
        "QScrollBar::add-line:vertical,"
        "QScrollBar::sub-line:vertical {"
        "   height: 0px;"
        "}"
        );
    scrollArea->setWidgetResizable(true);
    scrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    scrollArea->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);

    QWidget* gridContainer = new QWidget();
    QGridLayout* gridLayout = new QGridLayout();
    gridContainer->setLayout(gridLayout);
    QHBoxLayout* btn_layout = new QHBoxLayout();

    const std::vector<std::string> deckNames = parser_->GetDeckList();
    QStringList files;
    for (const auto& name : deckNames) {
        files << QString::fromStdString(name);
    }

    int row = 0;
    int col = 0;
    if (!files.empty()) {
        for (const QString &fileName : files) {
            QPushButton* buttonDeck = new QPushButton(fileName);
            buttonDeck->setFixedSize(150, 210);
            buttonDeck->setStyleSheet(
                "QPushButton {"
                "   background-color: #f2f4fc;"
                "   border: 1px solid #412ea5;"
                "   border-radius: 20px;"
                "   font-size: 15px;"
                "   font-weight: bold;"
                "   padding: 5px;"
                "   color: #412ea5;"
                "}"
                );
            gridLayout ->addWidget(buttonDeck, row, col);
            connect(buttonDeck, &QPushButton::clicked, this, [this, buttonDeck]() {
                onDeckButtonClick(buttonDeck);
            });

            col++;
            if (col >= 5) {
                col = 0;
                row++;
            }
        }

    }

    QPushButton* buttonPlusDeck = new QPushButton();
    buttonPlusDeck->setIcon(QIcon(":/icons/icons/plus.svg"));
    buttonPlusDeck->setIconSize(QSize(50, 50));
    buttonPlusDeck->setFixedSize(150, 210);
    buttonPlusDeck->setStyleSheet(
        "QPushButton {"
        "   background-color: #e8ecfa;"
        "   border: 1px solid #412ea5;"
        "   border-radius: 20px;"
        "   font-size: 20px;"
        "   padding: 5px;"
        "   color: white;"
        "}"
        "QPushButton:pressed {"
        "   background-color: #f2f4fc;"
        "   border: 1px solid #412ea5;"
        "}"
        );
    gridLayout ->addWidget(buttonPlusDeck, row, col);
    connect(buttonPlusDeck, &QPushButton::clicked, this, &MainWindow::addNewDeck);
    scrollArea->setWidget(gridContainer);
    mainLayout->addWidget(scrollArea);

    const QString BUTTON_STYLE_MENU_PAGE =
        "QPushButton {"
        "   background-color: #f2f4fc;"
        "   border: 1px solid #e3edf5;"
        "   border-radius: 20px;"
        "   font-size: 20px;"
        "   padding: 20px 20px;"
        "   font-weight: bold;"
        "   color: #412ea5;"
        "}"
        "QPushButton:pressed {"
        "   background-color: #d5dbf5;"
        "   border: 1px solid #412ea5;"
        "}";
    QPushButton* btn_startGame = new QPushButton("Start game");
    btn_startGame->setStyleSheet(BUTTON_STYLE_MENU_PAGE);
    btn_layout->addWidget(btn_startGame);
    connect(btn_startGame, &QPushButton::clicked, this, &MainWindow::startGame);

    QPushButton* btn_editDeck = new QPushButton("Edit deck");
    btn_editDeck->setStyleSheet(BUTTON_STYLE_MENU_PAGE);
    btn_layout->addWidget(btn_editDeck);
    connect(btn_editDeck, &QPushButton::clicked, this, &MainWindow::editDeck);

    QPushButton* btn_dltDeck = new QPushButton("Delete deck");
    btn_dltDeck->setStyleSheet(BUTTON_STYLE_MENU_PAGE);
    btn_layout->addWidget(btn_dltDeck);
    connect(btn_dltDeck, &QPushButton::clicked, this, &MainWindow::deleteDeck);

    btn_layout->setContentsMargins(24, 20, 24, 20);
    mainLayout->addLayout(btn_layout);

    stackedWidget->addWidget(menuPage);
}


void MainWindow::startGame() {
    if (!selectedButton) return;

    QString deckName = selectedButton->text();
    currentDeck_ = parser_->LoadDeck(deckName.toStdString());

    gameController_ = std::make_unique<Controller>(currentDeck_, *parser_);
    gameController_->Start();

    createGamePage();
    UpdateWindow();
    stackedWidget->setCurrentWidget(gamePage);
}

void MainWindow::editDeck() {
    if (!selectedButton) return;

    if (gameController_) {
        gameController_->SaveProgress();
    }

    QString deckName = selectedButton->text();
    currentDeck_ = parser_->LoadDeck(deckName.toStdString());

    createEditCardPage();
    stackedWidget->setCurrentWidget(editCardPage);
}

void MainWindow::addNewDeck() {
    currentDeck_ = Deck("New Deck");
    createEditCardPage();
    stackedWidget->setCurrentWidget(editCardPage);
}

void MainWindow::createGamePage() {
    gamePage = new QWidget();
    QVBoxLayout* GamePage_layout = new QVBoxLayout(gamePage);

    // top button
    QHBoxLayout* top_panel_layout = new QHBoxLayout();
    QPushButton* btn_back = new QPushButton();
    QPushButton* reset = new QPushButton();
    btn_back->setIcon(QIcon(":/icons/icons/back.svg"));
    btn_back->setIconSize(QSize(30, 30));
    connect(btn_back, &QPushButton::clicked, this, [this]() {
        if (gameController_) {
            gameController_->SaveProgress();
        }
        stackedWidget->setCurrentWidget(menuPage);
    });
    btn_back->setStyleSheet(
        "QPushButton {"
        "   background: transparent;"
        "   border: none;"
        "}"
        );
    reset->setStyleSheet(
        "QPushButton {"
        "   background: transparent;"
        "   border: none;"
        "}"
        );
    reset->setIcon(QIcon(":/icons/icons/reset.svg"));
    reset->setIconSize(QSize(30, 30));
    QLabel* status = new QLabel("");
    GamePage_layout->addWidget(status);
    top_panel_layout->addWidget(btn_back);
    top_panel_layout->addStretch();
    top_panel_layout->addWidget(status);
    top_panel_layout->addStretch();
    top_panel_layout->addWidget(reset);
    connect(reset, &QPushButton::clicked, this, &MainWindow::onResetClick);
    GamePage_layout->addLayout(top_panel_layout);

    GamePage_layout->addStretch();

    // card
    QWidget* cardContainer = new QWidget();
    QGridLayout* containerLayout = new QGridLayout(cardContainer);
    containerLayout->setContentsMargins(0, 0, 0, 0);
    questionLabel_ = new QLabel();
    questionLabel_->setFixedSize(400, 300);
    questionLabel_->setWordWrap(true);
    questionLabel_->setAlignment(Qt::AlignCenter);
    questionLabel_->setAutoFillBackground(true);
    questionLabel_->setStyleSheet(
        "QLabel  {"
        "   background-color: #f2f4fc;"
        "   border: 1px solid #e3edf5;"
        "   border-radius: 20px;"
        "   font-size: 20px;"
        "   padding: 5px;"
        "   color: #412ea5;"
        "}"
        );
    QPushButton* transparentButton = new QPushButton();
    transparentButton->setFixedSize(400, 300);
    transparentButton->setStyleSheet(
        "QPushButton {"
        "   background: transparent;"
        "   border: none;"
        "   border-radius: 20px;"
        "}"
        "QPushButton:hover {"
        "   background-color: rgba(65, 46, 165, 0.05);"
        "}"
        "QPushButton:pressed {"
        "   background-color: rgba(65, 46, 165, 0.1);"
        "}"
        );
    transparentButton->setCursor(Qt::PointingHandCursor);
    containerLayout->addWidget(questionLabel_, 0, 0);
    containerLayout->addWidget(transparentButton, 0, 0);

    connect(transparentButton, &QPushButton::clicked, this, [this]() {
        if (!gameController_ || !gameController_->HasNext()) return;

        const Card& card = gameController_->GetCurrentCard();
        QString question = QString::fromStdString(card.GetQuestion());
        QString answer = QString::fromStdString(card.GetAnswer());

        if (questionLabel_->text() == question) {
            questionLabel_->setText(answer);
            questionLabel_->setStyleSheet(
                    "QLabel {"
                    "   background-color: #b8c5d5;"
                    "   border: 1px solid #e3edf5;"
                    "   border-radius: 20px;"
                    "   font-size: 20px;"
                    "   padding: 5px;"
                    "   color: #412ea5;"
                    "}"
                );
        } else {
            questionLabel_->setText(question);
            questionLabel_->setStyleSheet(
                "QLabel {"
                "   background-color: #f2f4fc;"
                "   border: 1px solid #e3edf5;"
                "   border-radius: 20px;"
                "   font-size: 20px;"
                "   padding: 5px;"
                "   color: #412ea5;"
                "}"
                );
        }
    });
    QHBoxLayout* center_panel_layout = new QHBoxLayout();
    center_panel_layout->addStretch();
    center_panel_layout->addWidget(cardContainer);
    center_panel_layout->addStretch();
    GamePage_layout->addLayout(center_panel_layout);

    GamePage_layout->addStretch();

    // question - answer
    QHBoxLayout* contoller = new QHBoxLayout();
    contoller->addStretch();
    const QString BUTTON_STYLE =
        "QPushButton {"
        "   background-color: #f2f4fc;"
        "   border: 1px solid #e3edf5;"
        "   border-radius: 20px;"
        "   font-size: 20px;"
        "   padding: 20px 100px;"
        "   font-weight: bold;"
        "   color: #412ea5;"
        "}"
        "QPushButton:pressed {"
        "   background-color: #d5dbf5;"
        "   border: 1px solid #412ea5;"
        "}";

    QPushButton* easy = new QPushButton("easy");
    easy->setStyleSheet(BUTTON_STYLE);
    QPushButton* hard = new QPushButton("hard");
    hard->setStyleSheet(BUTTON_STYLE);
    contoller->addWidget(easy);
    contoller->addWidget(hard);
    contoller->addStretch();

    connect(easy, &QPushButton::clicked, this, &MainWindow::onEasyClick);
    connect(hard, &QPushButton::clicked, this, &MainWindow::onHardClick);
    GamePage_layout->addLayout(contoller);

    stackedWidget->addWidget(gamePage);
}

void MainWindow::onResetClick(){
    if (!selectedButton) return;
    QString deckName = selectedButton->text();
    currentDeck_ = parser_->LoadDeck(deckName.toStdString());
    currentDeck_.ResetProgress();
    parser_->SaveDeck(currentDeck_);

    if (gameController_) {//reset game
        gameController_ = std::make_unique<Controller>(currentDeck_, *parser_);
        gameController_->Start();
    }
    UpdateWindow();
}

void MainWindow::onEasyClick() {
    if (!gameController_ || !gameController_->HasNext()) return;

    gameController_->onEasy();
    UpdateWindow();
}

void MainWindow::onHardClick() {
    if (!gameController_ || !gameController_->HasNext()) return;
    if (!questionLabel_) return;

    const Card& card = gameController_->GetCurrentCard();
    QString question = QString::fromStdString(card.GetQuestion());
    QString answer = QString::fromStdString(card.GetAnswer());

    if (questionLabel_->text() == question) {
        questionLabel_->setText(answer);
        questionLabel_->setStyleSheet(
            "QLabel {"
            "   background-color: #b8c5d5;"
            "   border: 1px solid #e3edf5;"
            "   border-radius: 20px;"
            "   font-size: 20px;"
            "   padding: 5px;"
            "   color: #412ea5;"
            "}"
            );
    } else if (questionLabel_->text() == answer) {
        gameController_->onHard();
        UpdateWindow();
    }
}

void MainWindow::UpdateWindow() {
    if (!gameController_ || !gameController_->HasNext()) {
        questionLabel_->setText("All cards learned!");
        return;
    }
    if (!questionLabel_) return;

    const Card& card = gameController_->GetCurrentCard();
    questionLabel_->setText(QString::fromStdString(card.GetQuestion()));
    questionLabel_->setStyleSheet(
        "QLabel {"
        "   background-color: #f2f4fc;"
        "   border: 1px solid #e3edf5;"
        "   border-radius: 20px;"
        "   font-size: 20px;"
        "   padding: 5px;"
        "   color: #412ea5;"
        "}"
    );
}

void MainWindow::createEditCardPage() {
    if (currentDeck_.GetName().empty()) {
        currentDeck_ = Deck();
    }

    editCardPage = new QWidget();
    QHBoxLayout* editDeckPage_layout = new QHBoxLayout(editCardPage);

    QVBoxLayout* edit_layout = new QVBoxLayout();

    const QString BUTTON_STYLE =
        "QPushButton, QTextEdit, QTableWidget, QLineEdit {"
        "   background-color: #f2f4fc;"
        "   border: 1px solid #e3edf5;"
        "   border-radius: 15px;"
        "   font-size: 15px;"
        "   padding: 5px;"
        "   color: #412ea5;"
        "}"
        "QPushButton:pressed {"
        "   background-color: #d5dbf5;"
        "   border: 1px solid #412ea5;"
        "}";
    QTextEdit* question_text = new QTextEdit (this);
    question_text->setStyleSheet(BUTTON_STYLE);
    question_text->setPlaceholderText("Enter question");
    QTextEdit* answer_text = new QTextEdit (this);
    answer_text->setPlaceholderText("Enter answer");
    answer_text->setStyleSheet(BUTTON_STYLE);
    edit_layout->addWidget(question_text);
    edit_layout->addWidget(answer_text);

    QPushButton* add = new QPushButton("Add");
    QPushButton* dlt = new QPushButton("Delete");
    QPushButton* save = new QPushButton("Save");
    QPushButton* btn_back = new QPushButton("Back");
    add->setStyleSheet(BUTTON_STYLE);
    dlt->setStyleSheet(BUTTON_STYLE);
    save->setStyleSheet(BUTTON_STYLE);
    btn_back->setStyleSheet(BUTTON_STYLE);

    connect(btn_back, &QPushButton::clicked, this, [this]() {
        parser_->SaveDeck(currentDeck_);
        stackedWidget->setCurrentWidget(menuPage);
    });
    connect(add, &QPushButton::clicked, this, [this, question_text, answer_text]() {
        QString question = question_text->toPlainText().trimmed();
        QString answer = answer_text->toPlainText().trimmed();
        if (!question.isEmpty() && !answer.isEmpty()) {
            currentDeck_.AddCard(question.toStdString(), answer.toStdString());
            updateCardsTable();
            question_text->clear();
            answer_text->clear();
        }
    });
    connect(dlt, &QPushButton::clicked, this, [this, question_text, answer_text]() {
        QString question = question_text->toPlainText().trimmed();
        if (question.isEmpty()) {
            return;
        }
        currentDeck_.RemoveCard(question.toStdString());
        updateCardsTable();
        question_text->clear();
        answer_text->clear();
    });
    connect(save, &QPushButton::clicked, this, &MainWindow::saveDeck);
    edit_layout->addWidget(add);
    edit_layout->addWidget(dlt);
    edit_layout->addWidget(save);
    edit_layout->addWidget(btn_back);

    QVBoxLayout* deck_layout = new QVBoxLayout();
    QLineEdit* name_deck = new QLineEdit();
    name_deck->setObjectName("deckNameEdit");
    name_deck->setStyleSheet(BUTTON_STYLE);
    name_deck->setPlaceholderText("Enter name deck");
    name_deck->setText(QString::fromStdString(currentDeck_.GetName()));
    name_deck->setMaxLength(15);

    QTableWidget* table_cards = new QTableWidget();
    table_cards->setRowCount(0);
    table_cards->setColumnCount(2);
    table_cards->setHorizontalHeaderLabels({"Question", "Answer"});
    table_cards->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Stretch);
    table_cards->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    table_cards->setSelectionBehavior(QAbstractItemView::SelectRows);
    table_cards->verticalHeader()->setVisible(false);
    table_cards->setFocusPolicy(Qt::NoFocus);
    const QString TABLE_STYLE =
        "QTableWidget {"
        "   background-color: #f2f4fc;"
        "   border: 1px solid #e3edf5;"
        "   border-radius: 15px;"
        "   font-size: 15px;"
        "   color: #412ea5;"
        "   gridline-color: transparent;"
        "}"
        "QTableWidget::item {"
        "   padding: 5px;"
        "   border: none;"
        "}"
        "QTableWidget::item:selected {"
        "   background-color: #d5dbf5;"
        "   color: #412ea5;"
        "}"
        "QHeaderView::section {"
        "   background-color: #e8ecfa;"
        "   border: none;"
        "   padding: 5px;"
        "   font-weight: bold;"
        "   color: #412ea5;"
        "}"
        "QScrollBar:vertical {"
        "   background: #f2f4fc;"
        "   width: 12px;"
        "   margin: 0px;"
        "   border-radius: 6px;"
        "}"
        "QScrollBar::handle:vertical {"
        "   background: #c5cde8;"
        "   min-height: 30px;"
        "   border-radius: 6px;"
    "}";
    table_cards->setStyleSheet(TABLE_STYLE);
    auto& cards = currentDeck_.GetDeck();
    int row = 0;

    for (const auto& [id, card] : cards) {
        table_cards->insertRow(row);
        table_cards->setItem(row, 0, new QTableWidgetItem(QString::fromStdString(card.GetQuestion())));
        table_cards->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(card.GetAnswer())));
        row++;
    }
    connect(table_cards, &QTableWidget::cellClicked, this, [question_text, answer_text, table_cards](int row) {
                QString question = table_cards->item(row, 0)->text().trimmed();
                QString answer = table_cards->item(row, 1)->text().trimmed();
                question_text->setText(question);
                answer_text->setText(answer);
            });
    std::vector<std::string> deckNames = parser_->GetDeckList();

    deck_layout->addWidget(name_deck);
    deck_layout->addWidget(table_cards);

    editDeckPage_layout->addLayout(edit_layout);
    editDeckPage_layout->addLayout(deck_layout);

    stackedWidget->addWidget(editCardPage);
}

void MainWindow::saveDeck() {
    QLineEdit* nameEdit = editCardPage->findChild<QLineEdit*>("deckNameEdit");
    QString newName = nameEdit->text().trimmed();
    if (newName.isEmpty()) {
        QMessageBox::warning(this, "Warning", "Please enter a deck name!");
        return;
    }

    std::string oldName = currentDeck_.GetName();
    if (oldName != newName.toStdString()) {
        if (!oldName.empty()) {
            parser_->DeleteDeck(oldName);
        }
        Deck newDeck(newName.toStdString());
        for (const auto& [id, card] : currentDeck_.GetDeck()) {
            newDeck.AddCard(card.GetQuestion(), card.GetAnswer());
        }
        currentDeck_ = std::move(newDeck);
    }

    parser_->SaveDeck(currentDeck_);

    if (editCardPage) {
        stackedWidget->removeWidget(editCardPage);
        delete editCardPage;
        editCardPage = nullptr;
    }

    refreshMenuPage();
}

void MainWindow::updateCardsTable() {
    if (!editCardPage) return;
    QTableWidget* table = editCardPage->findChild<QTableWidget*>();
    if (!table) return;

    table->setRowCount(0);
    int row = 0;
    for (const auto& [id, card] : currentDeck_.GetDeck()) {
        table->insertRow(row);
        table->setItem(row, 0, new QTableWidgetItem(QString::fromStdString(card.GetQuestion())));
        table->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(card.GetAnswer())));
        row++;
    }
}

void MainWindow::deleteDeck() {
    if (!selectedButton) {
        return;
    }

    QString deckName = selectedButton->text();
    parser_->DeleteDeck(deckName.toStdString());

    selectedButton = nullptr;
    refreshMenuPage();
}
