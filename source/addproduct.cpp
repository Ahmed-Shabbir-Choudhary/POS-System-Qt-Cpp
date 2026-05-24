#include "addproduct.h"
#include "qtablewidget.h"
#include "ui_addproduct.h"
#include "mainwindow.h"
#include <QSqlDatabase>
#include <QLineEdit>
#include <QString>
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include <QMessageBox>
#include <QRegularExpression>

addProduct::addProduct(MainWindow *parent)
    : QDialog(parent),
    ui(new Ui::addProduct),
    mainWindow(parent)
{
    ui->setupUi(this);
}

addProduct::~addProduct()
{
    delete ui;
}

void addProduct::on_pushButton_NWprodSave_clicked()
{
    QString barcode = ui->lineEdit_NWprodCode->text().trimmed();
    QString prodName = ui->lineEdit_NWprodName->text().trimmed();
    QString qty = ui->lineEdit_NWprodQuantity->text().trimmed();
    QString sale = ui->lineEdit_NWsalePrice->text().trimmed();
    QString cost = ui->lineEdit_NWcostPrice->text().trimmed();
    QString unit = ui->lineEdit_NWprodUnit->text().trimmed();

    if (barcode.isEmpty()) {
        QMessageBox::warning(this, "Input Error", "Barcode is required.");
        return;
    }
    if (prodName.isEmpty()) {
        QMessageBox::warning(this, "Input Error", "Product Name is required.");
        return;
    }
    if (qty.isEmpty()) {
        QMessageBox::warning(this, "Input Error", "Quantity is required.");
        return;
    }
    if (sale.isEmpty()) {
        QMessageBox::warning(this, "Input Error", "Sale Price is required.");
        return;
    }
    if (cost.isEmpty()) {
        QMessageBox::warning(this, "Input Error", "Cost Price is required.");
        return;
    }
    if (unit.isEmpty()) {
        QMessageBox::warning(this, "Input Error", "Unit of Measurement is required.");
        return;
    }

    QRegularExpression qtyRegex("^[\\d]+$");
    if (!qtyRegex.match(qty).hasMatch()) {
        QMessageBox::warning(this, "Input Error", "Quantity can only contain digits.");
        return;
    }

    QRegularExpression saleRegex("^[\\d]+$");
    if (!saleRegex.match(sale).hasMatch()) {
        QMessageBox::warning(this, "Input Error", "Sale Price can only contain digits.");
        return;
    }

    QRegularExpression costRegex("^[\\d]+$");
    if (!costRegex.match(cost).hasMatch()) {
        QMessageBox::warning(this, "Input Error", "Cost Price can only contain digits.");
        return;
    }

    QRegularExpression unitRegex("^[\\d]+$");
    if (unitRegex.match(unit).hasMatch()) {
        QMessageBox::warning(this, "Input Error", "Units cannot contain digits.");
        return;
    }

    QSqlQuery query;
    query.prepare("INSERT INTO Products (Barcode, ProductName, Quantity, SalePrice, CostPrice, Unit) "
                  "VALUES (?, ?, ?, ?, ?, ?)");
    query.addBindValue(barcode);
    query.addBindValue(prodName);
    query.addBindValue(qty);
    query.addBindValue(sale);
    query.addBindValue(cost);
    query.addBindValue(unit);
    if (!query.exec()) {
        qDebug() << "Insert failed:" << query.lastError().text();
    } else {
        qDebug() << "Product inserted successfully.";
    }

    emit productAdded();

    QMessageBox::information(this, "Success", "Product added successfully!");
    this->close();
}

void addProduct::fillLineEdits(QTableWidget *table) {
    int row = table->currentRow();
    if (row == -1) {
        QMessageBox::warning(this, "Selection Error", "No row selected.");
        return;
    }

    qDebug() << "Current row: " << table->currentRow();
    if (table->item(row, 0))
        ui->lineEdit_NWprodCode->setText(table->item(row, 1)->text());
    else
        ui->lineEdit_NWprodCode->clear();

    if (table->item(row, 1))
        ui->lineEdit_NWprodName->setText(table->item(row, 2)->text());
    else
        ui->lineEdit_NWprodName->clear();

    if (table->item(row, 2))
        ui->lineEdit_NWprodQuantity->setText(table->item(row, 3)->text());
    else
        ui->lineEdit_NWprodQuantity->clear();

    if (table->item(row, 3))
        ui->lineEdit_NWsalePrice->setText(table->item(row, 4)->text());
    else
        ui->lineEdit_NWsalePrice->clear();

    if (table->item(row, 3))
        ui->lineEdit_NWcostPrice->setText(table->item(row, 5)->text());
    else
        ui->lineEdit_NWcostPrice->clear();

    if (table->item(row, 3))
        ui->lineEdit_NWprodUnit->setText(table->item(row, 6)->text());
    else
        ui->lineEdit_NWprodUnit->clear();

    QString name = table->item(row, 2)->text();

    QMessageBox::StandardButton reply;
    reply = QMessageBox::question(this, "Confirm Deletion",
                                  "Are you sure you want to delete the supplier: " + name + "?",
                                  QMessageBox::Yes | QMessageBox::No);
    if (reply != QMessageBox::Yes) {
        return;
    }

    QSqlQuery query;
    query.prepare("DELETE FROM Products WHERE ProductName = :name");
    query.bindValue(":name", name);

    if (!query.exec()) {
        QMessageBox::critical(this, "Database Error", "Failed to delete Product: " + query.lastError().text());
        return;
    }

    table->removeRow(row);

    QMessageBox::information(this, "Success", "Product deleted successfully.");
}
