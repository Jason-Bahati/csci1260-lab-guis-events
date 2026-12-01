#include "MainWindow.h"

#include <QGridLayout>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <stdexcept>

// Builds the window, then subscribes to everything it needs to hear.
MainWindow::MainWindow()
{
    BuildControls();

    // TODO: Part C, demo. Subscribe to bar.OrderPlaced.
    bar.OrderPlaced.subscribe(
        [this](auto sender, const auto& e) { Bar_OrderPlaced(sender, e); });

    // TODO: Exercise 3. Subscribe to bar.OrderReady and bar.AllCaughtUp.
    bar.OrderReady.subscribe(
        [this](auto sender, const auto& e) { Bar_OrderReady(sender, e); });
    bar.AllCaughtUp.subscribe(
        [this](auto sender, const auto& e) { Bar_AllCaughtUp(sender, e); });

    // TODO: Part D, demo. Connect textChanged on both boxes to a handler,
    // then set the buttons for an empty window.

    connect(CustomerBox, &QLineEdit::textChanged, this,
            &MainWindow::Boxes_TextChanged);
    connect(DrinkBox, &QLineEdit::textChanged, this,
            &MainWindow::Boxes_TextChanged);
    // TODO: Exercise 4. Connect a Rewards object to the bar and
    // subscribe to its FreeDrinkEarned event.

    rewards.Connect(bar);
    rewards.FreeDrinkEarned.subscribe([this](auto sender, const auto& e) {
        Rewards_FreeDrinkEarned(sender, e);
    });

    UpdateButtons();
}

// Builds every control on the window. C# keeps this part in MainWindow.axaml.
void MainWindow::BuildControls()
{
    setWindowTitle("Corner Cup");
    resize(560, 430);

    QVBoxLayout* page = new QVBoxLayout(this);
    page->setContentsMargins(20, 20, 20, 20);
    page->setSpacing(12);

    QLabel* title = new QLabel("Corner Cup");
    title->setStyleSheet("font-size: 24px; font-weight: bold;");
    page->addWidget(title);

    // TODO: Part C, demo. Build the rest of the window here, between the
    // title and the stretch. Give each control the object name the check
    // looks for with setObjectName, and connect each button's clicked
    // signal to its click handler.
    //

    QHBoxLayout* entryRow = new QHBoxLayout;
    entryRow->setSpacing(8);

    CustomerBox = new QLineEdit;
    CustomerBox->setObjectName("CustomerBox");
    CustomerBox->setPlaceholderText("Name");
    CustomerBox->setFixedWidth(150);
    entryRow->addWidget(CustomerBox);

    DrinkBox = new QLineEdit;
    DrinkBox->setObjectName("DrinkBox");
    DrinkBox->setPlaceholderText("Drink");
    DrinkBox->setFixedWidth(150);
    entryRow->addWidget(DrinkBox);

    PlaceButton = new QPushButton("Place order");
    PlaceButton->setObjectName("PlaceButton");
    connect(PlaceButton, &QPushButton::clicked, this,
            &MainWindow::PlaceButton_Click);
    entryRow->addWidget(PlaceButton);

    entryRow->addStretch();
    page->addLayout(entryRow);

    // Two columns: Waiting and Ready for pickup.
    QGridLayout* lists = new QGridLayout;
    lists->setHorizontalSpacing(12);
    lists->setVerticalSpacing(4);

    QLabel* waitingHeader = new QLabel("Waiting");
    waitingHeader->setStyleSheet("font-weight: 600;");
    lists->addWidget(waitingHeader, 0, 0);

    QLabel* pickupHeader = new QLabel("Ready for pickup");
    pickupHeader->setStyleSheet("font-weight: 600;");
    lists->addWidget(pickupHeader, 0, 1);

    WaitingList = new QListWidget;
    WaitingList->setObjectName("WaitingList");
    WaitingList->setFixedHeight(170);
    lists->addWidget(WaitingList, 1, 0);

    PickupList = new QListWidget;
    PickupList->setObjectName("PickupList");
    PickupList->setFixedHeight(170);
    lists->addWidget(PickupList, 1, 1);

    page->addLayout(lists);

    ReadyButton = new QPushButton("Mark next ready");
    ReadyButton->setObjectName("ReadyButton");
    connect(ReadyButton, &QPushButton::clicked, this,
            &MainWindow::ReadyButton_Click);
    page->addWidget(ReadyButton);

    StatusText = new QLabel;
    StatusText->setObjectName("StatusText");
    page->addWidget(StatusText);

    RewardText = new QLabel;
    RewardText->setObjectName("RewardText");
    RewardText->setStyleSheet("font-weight: 600;");
    page->addWidget(RewardText);

    page->addStretch();
}

// Write the click handlers, the event handlers, and the helper
// methods below this line. Declare each one in MainWindow.h too.
//

void MainWindow::PlaceButton_Click()
{
    try {
        bar.Place(CustomerBox->text().toStdString(),
                  DrinkBox->text().toStdString());
        CustomerBox->clear();
        DrinkBox->clear();
        StatusText->clear();
    }
    catch (const std::invalid_argument& ex) {
        StatusText->setText(ex.what());
    }
}

void MainWindow::Bar_OrderPlaced(const void*, const OrderEventArgs&)
{
    ShowWaiting();
    UpdateButtons();
}

void MainWindow::ReadyButton_Click()
{
    bar.FinishNext();
}

void MainWindow::Bar_OrderReady(const void*, const OrderEventArgs& e)
{
    PickupList->addItem(
        QString("#%1 %2")
            .arg(e.GetOrder().GetNumber())
            .arg(QString::fromStdString(e.GetOrder().GetCustomer())));
    ShowWaiting();
    UpdateButtons();
}

void MainWindow::Bar_AllCaughtUp(const void*, const EmptyArgs&)
{
    StatusText->setText("All caught up.");
}

void MainWindow::Boxes_TextChanged()
{
    UpdateButtons();
}

void MainWindow::Rewards_FreeDrinkEarned(const void*, const OrderEventArgs& e)
{
    RewardText->setText("Free drink earned: " +
                        QString::fromStdString(e.GetOrder().GetCustomer()));
}

void MainWindow::ShowWaiting()
{
    WaitingList->clear();
    for (const Order& order : bar.Waiting()) {
        WaitingList->addItem(QString::fromStdString(order.ToString()));
    }
}

void MainWindow::UpdateButtons()
{
    PlaceButton->setEnabled(!CustomerBox->text().trimmed().isEmpty() &&
                            !DrinkBox->text().trimmed().isEmpty());
    ReadyButton->setEnabled(bar.GetWaitingCount() > 0);
}
