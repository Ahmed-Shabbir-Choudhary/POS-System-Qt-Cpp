#ifndef RECEIPT_H
#define RECEIPT_H

#include <QDialog>
#include <QTableWidget>

namespace Ui {
class Receipt;
}

class Receipt : public QDialog
{
    Q_OBJECT

public:
    explicit Receipt(QWidget *parent = nullptr);
    ~Receipt();

public slots:

    void populateTable(QAbstractItemModel *model); // Slot to populate table

private:
    Ui::Receipt *ui;
};

#endif // RECEIPT_H
