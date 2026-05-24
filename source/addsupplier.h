#ifndef ADDSUPPLIER_H
#define ADDSUPPLIER_H

#include "mainwindow.h"
#include <QDialog>

class MainWindow;

namespace Ui {
class AddSupplier;
}

class AddSupplier : public QDialog
{
    Q_OBJECT

public:
    explicit AddSupplier(QWidget *parent = nullptr);
    explicit AddSupplier(MainWindow *parent = nullptr);
    ~AddSupplier();
public slots:
    void fillLineEdits(QTableWidget *table);
signals:
    void supplierAdded();

private slots:
    void on_pushButton_NWsuppSave_clicked();

private:
    Ui::AddSupplier *ui;
    MainWindow *mainWindow;
};

#endif // ADDSUPPLIER_H
