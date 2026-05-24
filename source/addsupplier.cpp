#include "addsupplier.h"
#include "mainwindow.h"
#include "ui_addsupplier.h"
#include <QSqlDatabase>
#include <QLineEdit>
#include <QString>
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include <QMessageBox>
#include <QRegularExpression>

AddSupplier::AddSupplier(MainWindow *parent)
    : QDialog(parent),
    ui(new Ui::AddSupplier),
    mainWindow(parent)
{
    ui->setupUi(this);
}

AddSupplier::~AddSupplier()
{
    delete ui;
}

void AddSupplier::on_pushButton_NWsuppSave_clicked()
{
    QString supplierName = ui->lineEdit_NWsuppName->text().trimmed();
    QString address = ui->lineEdit_NWaddress->toPlainText().trimmed();
    QString phoneNum = ui->lineEdit_NWphNum->text().trimmed();
    QString email = ui->lineEdit_NWemail->text().trimmed();

    if (supplierName.isEmpty()) {
        QMessageBox::warning(this, "Input Error", "Supplier Name is required.");
        return;
    }
    if (address.isEmpty()) {
        QMessageBox::warning(this, "Input Error", "Address is required.");
        return;
    }
    if (phoneNum.isEmpty()) {
        QMessageBox::warning(this, "Input Error", "Phone Number is required.");
        return;
    }
    if (email.isEmpty()) {
        QMessageBox::warning(this, "Input Error", "Email is required.");
        return;
    }

    QRegularExpression phoneRegex("^[\\d\\+\\-]+$");
    if (!phoneRegex.match(phoneNum).hasMatch()) {
        QMessageBox::warning(this, "Input Error", "Phone Number can only contain digits, '+' and '-'.");
        return;
    }

    QSqlQuery query;
    query.prepare("INSERT INTO Supplier (SupplierName, Address, PhoneNum, Email) "
                  "VALUES (?, ?, ?, ?)");
    query.addBindValue(supplierName);
    query.addBindValue(address);
    query.addBindValue(phoneNum);
    query.addBindValue(email);
    if (!query.exec()) {
        qDebug() << "Insert failed:" << query.lastError().text();
    } else {
        qDebug() << "Supplier inserted successfully.";
    }

    emit supplierAdded();

    QMessageBox::information(this, "Success", "Supplier added successfully!");
    this->close();
}

void AddSupplier::fillLineEdits(QTableWidget *table) {
    int row = table->currentRow();
    if (row == -1) {
        QMessageBox::warning(this, "Selection Error", "No row selected.");
        return;
    }

    qDebug() << "Current row: " << table->currentRow();

    if (table->item(row, 0))
        ui->lineEdit_NWsuppName->setText(table->item(row, 1)->text());
    else
        ui->lineEdit_NWsuppName->clear();

    if (table->item(row, 1))
        ui->lineEdit_NWaddress->setText(table->item(row, 2)->text());
    else
        ui->lineEdit_NWaddress->clear();

    if (table->item(row, 2))
        ui->lineEdit_NWphNum->setText(table->item(row, 3)->text());
    else
        ui->lineEdit_NWphNum->clear();

    if (table->item(row, 3))
        ui->lineEdit_NWemail->setText(table->item(row, 4)->text());
    else
        ui->lineEdit_NWemail->clear();

    QString name = table->item(row, 1)->text();

    QMessageBox::StandardButton reply;
    reply = QMessageBox::question(this, "Confirm Deletion",
                                  "Are you sure you want to delete the supplier: " + name + "?",
                                  QMessageBox::Yes | QMessageBox::No);
    if (reply != QMessageBox::Yes) {
        return;
    }

    QSqlQuery query;
    query.prepare("DELETE FROM Supplier WHERE SupplierName = :name");
    query.bindValue(":name", name);

    if (!query.exec()) {
        QMessageBox::critical(this, "Database Error", "Failed to delete supplier: " + query.lastError().text());
        return;
    }

    table->removeRow(row);

    QMessageBox::information(this, "Success", "Supplier deleted successfully.");
}
