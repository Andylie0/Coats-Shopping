//
// Created by Taminea on 12-May-25.
//
#include <QFormLayout>
#include "GUI.h"
#include <QLayout>
#include <QLabel>
#include <QVBoxLayout>
#include <QPushButton>
#include <QLineEdit>
#include <QlistWidget>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QShortcut>
#include <QMessageBox>
#include <QKeySequence>


using namespace std;

GUI::GUI(std::string &repo, std::string &user, std::string &userType): serv(repo, user, userType) {
    this->initGUI();
    this->populateList();
    this->connectSignalsAndSlots();
}


void GUI::initGUI() {
    QVBoxLayout* adminLayout = new QVBoxLayout{};
    QLabel *allCoatsLabel= new QLabel{"All trench-coats"};
    adminLayout->addWidget(allCoatsLabel);

    QHBoxLayout *mainWindow = new QHBoxLayout{this};
    mainWindow->addLayout(adminLayout);

    allCoats = new QListWidget{};
    adminLayout->addWidget(allCoats);

    QFormLayout* coatsDetails = new QFormLayout{};
    lineSize = new QLineEdit{};
    linePrice = new QLineEdit{};
    lineQuantity = new QLineEdit{};
    lineColor = new QLineEdit{};
    lineLink = new QLineEdit{};

    coatsDetails->addRow("Size", lineSize);
    coatsDetails->addRow("Price", linePrice);
    coatsDetails->addRow("Quantity", lineQuantity);
    coatsDetails->addRow("Color", lineColor);
    coatsDetails->addRow("Link", lineLink);

    adminLayout->addLayout(coatsDetails);

    QGridLayout* adminButtonsLayout = new QGridLayout{};
    addButton = new QPushButton{"Add"};
    deleteButton = new QPushButton{"Delete"};
    updateButton = new QPushButton{"Update"};
    undoButton = new QPushButton{"Undo"};
    redoButton = new QPushButton{"Redo"};

    adminButtonsLayout->addWidget(addButton, 0 ,0 );
    adminButtonsLayout->addWidget(deleteButton, 0 ,1 );
    adminButtonsLayout->addWidget(updateButton, 0 ,2 );
    adminButtonsLayout->addWidget(undoButton);
    adminButtonsLayout->addWidget(redoButton);

    undoShortcut = new QShortcut(QKeySequence(Qt::CTRL | Qt::Key_Z), this);
    redoShortcut = new QShortcut(QKeySequence(Qt::CTRL | Qt::Key_Y), this);

    adminLayout->addLayout(adminButtonsLayout);

    auto middleLayout = new QFormLayout{};
    moveButton = new QPushButton{"Add to Cart"};
    backButton = new QPushButton{"Refresh"};
    showCartButton = new QPushButton{"Show Cart"};

    middleLayout->addWidget(moveButton);
    middleLayout->addWidget(backButton);
    middleLayout->addWidget(showCartButton);

    mainWindow->addLayout(middleLayout);

}

void GUI::populateList() {
    if (allCoats->count()>0)
        allCoats->clear();
    vector<Coats> coats = this->serv.getCoats();
    for (const auto &s : coats)
        allCoats->addItem(QString::fromStdString(std::to_string(s.getSize1()) + " || " + std::to_string(s.getPrice()) +  " || " +
            std::to_string(s.getQuantity()) + " || " + s.getColour() + " || " + s.getPhotographing()));
}


void GUI::connectSignalsAndSlots() {
    QObject::connect(this->addButton, &QPushButton::clicked, this, &GUI::addButtonHandler);
    QObject::connect(this->deleteButton, &QPushButton::clicked, this, &GUI::deleteButtonHandler);
    QObject::connect(this->allCoats, &QListWidget::itemClicked, this, &GUI::itemClickedHandler);
    QObject::connect(this->updateButton, &QPushButton::clicked, this, &GUI::updateButtonHandler);
    QObject::connect(this->moveButton, &QPushButton::clicked, this, &GUI::moveButtonHandler);
    QObject::connect(this->undoButton, &QPushButton::clicked, this, &GUI::undoButtonHandler);
    QObject::connect(this->undoShortcut, &QShortcut::activated, this, &GUI::undoButtonHandler);
    QObject::connect(this->redoButton, &QPushButton::clicked, this, &GUI::redoButtonHandler);
    QObject::connect(this->redoShortcut, &QShortcut::activated, this, &GUI::redoButtonHandler);
    QObject::connect(this->backButton, &QPushButton::clicked, this, &GUI::populateList);
    QObject::connect(this->showCartButton, &QPushButton::clicked, this, [this]() {
        if (!cartWindow) {
        cartWindow = new ShoppingCartWindow(serv);
    }
    cartWindow->refresh();
    cartWindow->show();
});
}

void GUI::selectedItem() {
    allCoats->setCurrentItem(allCoats->item(0));
}

void GUI::addButtonHandler() {
    this->ok = 2;
    QString size = lineSize->text();
    QString price = linePrice->text();
    QString quantity = lineQuantity->text();
    QString color = lineColor->text();
    QString link = lineLink->text();

    std::string sizeString = size.toStdString();
    std::string priceString = price.toStdString();
    std::string quantityString = quantity.toStdString();

    int size1 = std::stoi(sizeString);
    int price1 = std::stoi(priceString);
    int quantity1 = std::stoi(quantityString);

    Coats x(size1, price1, quantity1, color.toStdString(), link.toStdString());

    this->serv.addService(x);

    lineSize->clear();
    linePrice->clear();
    lineQuantity->clear();
    lineColor->clear();
    lineLink->clear();
    populateList();
}

void GUI::deleteButtonHandler() {
    this->ok = 2;
    Coats x =itemClickedHandler(this->allCoats->currentItem());

    this->serv.removeService(x);

    populateList();
}

Coats GUI::itemClickedHandler (QListWidgetItem *item) {
    QString ss = item->text();
    QStringList list = ss.split(" || ");
    int size = list[0].toInt();
    int price = list[1].toInt();
    int quantity = list[2].toInt();
    Coats x(size, price, quantity, list[3].toStdString(), list[4].toStdString());
    return x;
}

void GUI::updateButtonHandler() {
    this->ok = 2;
    Coats x = itemClickedHandler(this->allCoats->currentItem());\

    QString size = lineSize->text();
    QString price = linePrice->text();
    QString quantity = lineQuantity->text();
    QString color = lineColor->text();
    QString link = lineLink->text();

    int s = size.toInt();
    int p = price.toInt();
    int q = quantity.toInt();
    std::string c = color.toStdString();
    std::string l = link.toStdString();

    if (size.isEmpty())
        s = x.getSize1();
    if (price.isEmpty())
        p = x.getPrice();
    if (quantity.isEmpty())
        q = x.getQuantity();
    if (color.isEmpty())
        c = x.getColour();
    if (link.isEmpty())
        l = x.getPhotographing();

    Coats y(s, p, q, c, l);

    this->serv.updateService(x, y);

    lineSize->clear();
    linePrice->clear();
    lineQuantity->clear();
    lineColor->clear();
    lineLink->clear();
    populateList();
}

void GUI::undoButtonHandler() {
    serv.undoAction();
    populateList();
}

void GUI::redoButtonHandler() {
    serv.redoAction();
    populateList();
}

void GUI::writeToCopy() {
    std::ofstream fout("../copy.txt");
    for (auto const &s : this->serv.getCoats())
        fout<< s.getSize1() << "," << s.getPrice() << "," << s.getQuantity() << "," <<
            s.getColour() << "," << s.getPhotographing() << "\n";
    fout.close();
}

void GUI::moveButtonHandler() {
    if (allCoats->currentRow() == -1) {
        QMessageBox::warning(this, "Warning!", "No item selected");
        selectedItem();
    }
    if (this->ok == 2)
        this->writeToCopy(), this->ok = 1;
    else if (this->ok == 0)
        this->ok = 1;
    Coats x = itemClickedHandler(this->allCoats->currentItem());

    this->serv.removeService(x);
    this->serv.addUser(x);

    populateList();
}
