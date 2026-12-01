#pragma once

#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QPushButton>
#include <QWidget>

#include "CoffeeBar.h"
#include "OrderEventArgs.h"
#include "Rewards.h"

// MainWindow: the code behind the window. It shows the coffee bar and asks
// it to do things. Every decision about orders stays in CoffeeBar.
//
// Part C and Part D are written along with the Session 2 demos.
// Exercise 3 and Exercise 4 are yours.
class MainWindow : public QWidget {
    Q_OBJECT

  public:
    // Builds the window, then subscribes to everything it needs to hear.
    MainWindow();

  private:
    CoffeeBar bar;
    Rewards rewards;

    // TODO: Part C, demo. Add a pointer field for each control here.
    // The handout lists every control and the exact object name the check
    // looks for. A name that is spelled differently is a control the check
    // cannot find.
    QLineEdit* CustomerBox = nullptr;
    QLineEdit* DrinkBox = nullptr;
    QPushButton* PlaceButton = nullptr;
    QListWidget* WaitingList = nullptr;
    QListWidget* PickupList = nullptr;
    QPushButton* ReadyButton = nullptr;
    QLabel* StatusText = nullptr;
    QLabel* RewardText = nullptr;

    // Builds every control on the window. C# keeps this part in
    // MainWindow.axaml.
    void BuildControls();

    // Declare the click handlers, the event handlers, and the helper
    // methods below this line.
    void Bar_OrderPlaced(const void* sender, const OrderEventArgs& e);
    void Bar_OrderReady(const void* sender, const OrderEventArgs& e);
    void Bar_AllCaughtUp(const void* sender, const EmptyArgs& e);
    void Rewards_FreeDrinkEarned(const void* sender, const OrderEventArgs& e);
    void PlaceButton_Click();
    void ReadyButton_Click();
    void ShowWaiting();

    void Boxes_TextChanged();
    void UpdateButtons();
};
