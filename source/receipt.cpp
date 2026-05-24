#include "receipt.h"
#include "ui_receipt.h"
#include <QTimeEdit>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlQueryModel>
#include <QSqlError>
#include <QVBoxLayout>

Receipt::Receipt(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::Receipt)
{
    ui->setupUi(this);

    QSqlQuery compQuery;
    if (!compQuery.exec("SELECT * FROM CompDetails")) {
        qDebug() << "Query execution failed (CompDetails):" << compQuery.lastError().text();
        return;
    }

    if (compQuery.next()) {
        QString compName = compQuery.value(1).toString();
        QString compAddress = compQuery.value(2).toString();
        QString compCity = compQuery.value(5).toString();
        QString compCountry = compQuery.value(7).toString();
        QString compPhone = compQuery.value(8).toString();
        QString compEmail = compQuery.value(9).toString();

        ui->lineEdit_CName->setText(compName);
        ui->lineEdit_CAddress->setText(compAddress);
        ui->lineEdit_CCity->setText(compCity);
        ui->lineEdit_CCountry->setText(compCountry);
        ui->lineEdit_CUAN->setText(compPhone);
        ui->lineEdit_CEmail->setText(compEmail);
    } else {
        qDebug() << "No data found in CompDetails table.";
    }

    QSqlQuery saleQuery;
    if (!saleQuery.exec("SELECT TOP 1 * FROM SaleDetails ORDER BY [SaleDetailID] DESC")) {
        qDebug() << "Query execution failed (SaleDetails):" << saleQuery.lastError().text();
        return;
    }

    if (saleQuery.next()) {
        QString saleID = saleQuery.value(0).toString();
        QString subTotal = saleQuery.value(3).toString();
        QString discount = saleQuery.value(2).toString();
        QString total = saleQuery.value(1).toString();

        ui->lineEdit_CSaleID->setText(saleID);
        ui->lineEdit_CSubTotal->setText(subTotal);
        ui->lineEdit_CDiscount->setText(discount);
        ui->lineEdit_CTotal->setText(total);
    } else {
        qDebug() << "No data found in SaleDetails table.";
    }

    ui->dateTimeEdit->setDisplayFormat("dd/MM/yyyy, hh:mm AP");
    ui->dateTimeEdit->setDateTime(QDateTime::currentDateTime());

}

Receipt::~Receipt()
{
    delete ui;
}

void Receipt::populateTable(QAbstractItemModel *model) {
    ui->receiptTable->verticalHeader()->setVisible(false);
    ui->receiptTable->setColumnCount(model->columnCount());
    ui->receiptTable->setRowCount(model->rowCount());

    for (int col = 0; col < model->columnCount(); ++col) {
        ui->receiptTable->setHorizontalHeaderItem(col, new QTableWidgetItem(model->headerData(col, Qt::Horizontal).toString()));
    }

    for (int row = 0; row < model->rowCount(); ++row) {
        for (int col = 0; col < model->columnCount(); ++col) {
            QVariant data = model->data(model->index(row, col));
            ui->receiptTable->setItem(row, col, new QTableWidgetItem(data.toString()));
        }
    }
}
