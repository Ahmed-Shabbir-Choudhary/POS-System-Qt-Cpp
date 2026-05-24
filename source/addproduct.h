#ifndef ADDPRODUCT_H
#define ADDPRODUCT_H

#include "mainwindow.h"
#include <QDialog>

namespace Ui {
class addProduct;
}

class addProduct : public QDialog
{
    Q_OBJECT

public:
    explicit addProduct(QWidget *parent = nullptr);
    explicit addProduct(MainWindow *parent = nullptr);
    ~addProduct();

public slots:
    void fillLineEdits(QTableWidget *table);

signals:
    void productAdded();

private slots:
    void on_pushButton_NWprodSave_clicked();

private:
    Ui::addProduct *ui;
    MainWindow *mainWindow;
};

#endif // ADDPRODUCT_H
