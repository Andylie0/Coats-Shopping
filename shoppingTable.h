// ShoppingCartTableModel.h
#ifndef SHOPPINGCARTTABLEMODEL_H
#define SHOPPINGCARTTABLEMODEL_H

#include <QAbstractTableModel>
#include "Coats.h"
#include <vector>

class ShoppingCartTableModel : public QAbstractTableModel {
private:
    std::vector<Coats> data1;

public:
    explicit ShoppingCartTableModel(QObject* parent = nullptr);

    int rowCount(const QModelIndex& parent = QModelIndex()) const override;
    int columnCount(const QModelIndex& parent = QModelIndex()) const override;
    QVariant data(const QModelIndex& index, int role = Qt::DisplayRole) const override;
    QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const override;

    void setDataVector(const std::vector<Coats>& coats);
};

#endif // SHOPPINGCARTTABLEMODEL_H
