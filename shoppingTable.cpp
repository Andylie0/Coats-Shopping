// ShoppingCartTableModel.cpp
#include "shoppingTable.h"

ShoppingCartTableModel::ShoppingCartTableModel(QObject* parent)
        : QAbstractTableModel(parent) {}

int ShoppingCartTableModel::rowCount(const QModelIndex&) const {
    return data1.size();
}

int ShoppingCartTableModel::columnCount(const QModelIndex&) const {
    return 6;
}

QVariant ShoppingCartTableModel::data(const QModelIndex& index, int role) const {
    if (role != Qt::DisplayRole) return {};

    const Coats& c = data1[index.row()];
    switch (index.column()) {
        case 0: return index.row() + 1;
        case 1: return c.getSize1();
        case 2: return c.getPrice();
        case 3: return c.getQuantity();
        case 4: return QString::fromStdString(c.getColour());
        case 5: return QString::fromStdString(c.getPhotographing());
        default: return {};
    }
}

QVariant ShoppingCartTableModel::headerData(int section, Qt::Orientation orientation, int role) const {
    if (role != Qt::DisplayRole) return {};

    if (orientation == Qt::Horizontal) {
        switch (section) {
            case 0: return QString("Index");
            case 1: return "Size";
            case 2: return "Price";
            case 3: return "Quantity";
            case 4: return "Colour";
            case 5: return "Photograph";
            default: return {};
        }
    }
    return {};
}

void ShoppingCartTableModel::setDataVector(const std::vector<Coats>& coats) {
    beginResetModel();
    this->data1 = coats;
    endResetModel();
}
