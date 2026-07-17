#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QGridLayout>
#include <QMainWindow>
#include <QStackedWidget>
#include <QPushButton>
#include <QWidget>
#include <QLabel>
#include <memory>

#include "deck.h"
#include "controller.h"
#include "parser.h"


QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onDeckButtonClick(QPushButton* button);
    void onEasyClick();
    void onHardClick();
    void onResetClick();

private:
    QStackedWidget *stackedWidget;
    QWidget *menuPage;
    QWidget *gamePage;
    QWidget *editCardPage;

    QPushButton* selectedButton = nullptr;

    Deck currentDeck_;
    std::unique_ptr<Controller> gameController_;
    std::unique_ptr<Parser> parser_;

    QLabel* questionLabel_ = nullptr;

    void createMenuPage();
    void createGamePage();
    void createEditCardPage();

    void UpdateWindow();
    void updateCardsTable();
    void refreshMenuPage();
    void refreshGamePage();

    void startGame();
    void editDeck();
    void addNewDeck();
    void saveDeck();
    void deleteDeck();
};
#endif // MAINWINDOW_H
