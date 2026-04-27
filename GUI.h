//
// Created by Taminea on 12-May-25.
//

#ifndef GUI_H
#define GUI_H
#include <qwidget.h>
#include  "Service.h"
#include <QListWidget>
#include <QLineEdit>
#include <QShortcut>
#include "ShoppingCartWindow.h"
#include <QPushButton>

class GUI:
    public QWidget
{
private:
    int ok = 0;
    Service serv;
    QListWidget* allCoats;

    QAbstractTableModel* shoppingCart;

    QLineEdit* lineSize;
    QLineEdit* linePrice;
    QLineEdit* lineQuantity;
    QLineEdit* lineColor;
    QLineEdit* lineLink;

    QPushButton* addButton;
    QPushButton* deleteButton;
    QPushButton* updateButton;
    QPushButton* backButton;
    QPushButton* moveButton;
    QPushButton* showCartButton;
    QPushButton* undoButton;
    QPushButton* redoButton;

    ShoppingCartWindow* cartWindow = nullptr;

    QShortcut* undoShortcut;
    QShortcut* redoShortcut;


public:
    GUI(std::string &repo, std::string &user, std::string &userType);
    void initGUI();
    void populateList();
    void populateShoppingCart();
    void connectSignalsAndSlots();
    void addButtonHandler();
    void deleteButtonHandler();
    Coats itemClickedHandler(QListWidgetItem *item);
    void updateButtonHandler();
    void undoButtonHandler();
    void redoButtonHandler();
    void moveButtonHandler();
    void writeToCopy();
    void backButtonHandler();
    void selectedItem();
    void selectedItemShoppingCart();
    void nextButtonHandler();
    void prevButtonHandler();
};



#endif //GUI_H
