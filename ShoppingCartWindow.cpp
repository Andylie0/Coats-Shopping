// ShoppingCartWindow.cpp
#include "ShoppingCartWindow.h"
#include <QVBoxLayout>
#include <QMessageBox>

ShoppingCartWindow::ShoppingCartWindow(Service& service, QWidget* parent)
        : QWidget(parent), service(service) {
    this->setWindowTitle("Shopping Cart");

    QVBoxLayout* layout = new QVBoxLayout(this);
    tableView = new QTableView(this);
    model = new ShoppingCartTableModel(this);
    tableView->setModel(model);
    tableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    tableView->setSelectionMode(QAbstractItemView::SingleSelection);
    removeButton = new QPushButton("Remove");
    QObject::connect(removeButton, &QPushButton::clicked, this, &ShoppingCartWindow::removeButtonHandler);

    layout->addWidget(removeButton);
    layout->addWidget(tableView);
    refresh();
}

void ShoppingCartWindow::refresh() {
    model->setDataVector(service.userCoats());
}


void ShoppingCartWindow::removeButtonHandler() {
    QModelIndexList selected = tableView->selectionModel()->selectedRows();
    if (selected.empty()) {
        QMessageBox::warning(this, "Warning", "Please select an item to remove.");
        return;
    }
    int row = selected.first().row();
    const Coats& coat = service.userCoats()[row];
    service.removeUser(coat);
    service.addService(coat);
    refresh();
}