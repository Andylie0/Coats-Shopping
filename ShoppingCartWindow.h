// ShoppingCartWindow.h
#ifndef SHOPPINGCARTWINDOW_H
#define SHOPPINGCARTWINDOW_H

#include <QWidget>
#include <QTableView>
#include "shoppingTable.h"
#include "Service.h"
#include <QPushButton>

class ShoppingCartWindow : public QWidget {
    Q_OBJECT

private:
    QTableView* tableView;
    ShoppingCartTableModel* model;
    Service& service;
    QPushButton* removeButton;

public:
    explicit ShoppingCartWindow(Service& service, QWidget* parent = nullptr);
    void refresh();
    void removeButtonHandler();
};

#endif // SHOPPINGCARTWINDOW_H
