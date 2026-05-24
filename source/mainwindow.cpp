#include "mainwindow.h"
#include "receipt.h"
#include "ui_mainwindow.h"
#include "addsupplier.h"
#include "addproduct.h"
#include <QResizeEvent>
#include <QTimer>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlQueryModel>
#include <QSqlError>
#include <QDebug>
#include <QMessageBox>
#include <QStringList>
#include <QMap>
#include <QVBoxLayout>
#include <QSignalMapper>
#include <QPrinter>
#include <QPainter>
#include <iostream>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , numpadDock(new QDockWidget("Numpad", this))
    , numpadValue("")
{
    ui->setupUi(this);
    adjustTableColumns();

    if (ui->table_Total)
    {
        ui->table_Total->setRowCount(3);
        ui->table_Total->setColumnCount(1);

        ui->table_Total->setEditTriggers(QAbstractItemView::NoEditTriggers);

        for (int row = 0; row < ui->table_Total->columnCount(); ++row) {
            QTableWidgetItem *item = new QTableWidgetItem;
            item->setTextAlignment(Qt::AlignRight);
            ui->table_Total->setItem(row, 0, item);
        }

        ui->table_Total->horizontalHeader()->hide();

        // row headers
        QStringList rowHeaders = {"Subtotal  ", "Discount  ", "Total  "};
        ui->table_Total->setVerticalHeaderLabels(rowHeaders);

        int table_width = ui->table_Total->width();
        int row1_hgt = table_width * 0.3;
        int row2_hgt = table_width * 0.3;
        int row3_hgt = table_width * 0.4;

        ui->table_Total->setRowHeight(0, row1_hgt);
        ui->table_Total->setRowHeight(1, row2_hgt);
        ui->table_Total->setRowHeight(2, row3_hgt);
    }

    ui->tabWidget_2->setTabPosition(QTabWidget::West);

    ui->lineEdit_searchBar->setFocus();

    ui->btn_editSupplier->setEnabled(false);
    ui->btn_deleteSupplier->setEnabled(false);
    ui->btn_editProd->setEnabled(false);
    ui->btn_deleteProd->setEnabled(false);

    //database connection making here
    QSqlDatabase db = QSqlDatabase::addDatabase("QODBC");
    QString dsn = "POS_Database";
    db.setDatabaseName(dsn);

    if (!db.open()) {
        qDebug() << "Database connection failed:" << db.lastError().text();
        return;
    }
    qDebug() << "Database connected successfully.";

    loadProductData();//Updates product table

    loadSupplierData();//Updates supplier table

    getProductNamesFromTable(ui->table_Manage, prodNames, 4);

    connect(ui->lineEdit_searchBar, &QLineEdit::textEdited, this, &MainWindow::onSearchBarTextEdited);

    connect(ui->table_selectedItems, &QTableWidget::cellChanged, this, &MainWindow::on_table_selectedItems_cellChanged);

    connect(ui->table_selectedItems->model(), &QAbstractItemModel::rowsInserted, this, &MainWindow::updateTotalAmount);

    connect(ui->table_selectedItems, &QTableWidget::itemChanged, this, &MainWindow::updateTotalAmount);

    // numpad dock widget
    setupNumpad();

    ui->table_Total->setItem(1, 0, new QTableWidgetItem("0"));

    QSqlQuery query;
    query.prepare("SELECT * FROM SaleDetails");

    if (!query.exec()) {
        qDebug() << "Failed to execute query:" << query.lastError();
        return;
    }
    double tote = 0;
    while(query.next()){
        tote += query.value(1).toInt();
    }

    ui->lineEdit_TotalSales->setText("$" + QString::number(tote));
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::adjustTableColumns()
{
    if (ui->table_searchItems) // Adjust the left table
    {
        int table_width = ui->table_searchItems->width();
        int col1_width = table_width * 0.7;
        int col2_width = table_width * 0.3;

        ui->table_searchItems->setColumnWidth(0, col1_width);
        ui->table_searchItems->setColumnWidth(1, col2_width);
    }

    if (ui->table_selectedItems)
    {
        int table_width = ui->table_selectedItems->width();
        int col1_width = table_width * 0.1;
        int col2_width = table_width * 0.4;
        int col3_width = table_width * 0.15;
        int col4_width = table_width * 0.15;
        int col5_width = table_width * 0.2;

        ui->table_selectedItems->setColumnWidth(0, col1_width);
        ui->table_selectedItems->setColumnWidth(1, col2_width);
        ui->table_selectedItems->setColumnWidth(2, col3_width);
        ui->table_selectedItems->setColumnWidth(3, col4_width);
        ui->table_selectedItems->setColumnWidth(4, col5_width);
    }
    if (ui->table_Manage)
    {
        int table_width = ui->table_Manage->width();
        int col1_width = table_width * 0.05;
        int col2_width = table_width * 0.13;
        int col3_width = table_width * 0.3;
        int col4_width = table_width * 0.13;
        int col5_width = table_width * 0.13;
        int col6_width = table_width * 0.13;
        int col7_width = table_width * 0.13;

        ui->table_Manage->setColumnWidth(0, col1_width);
        ui->table_Manage->setColumnWidth(1, col2_width);
        ui->table_Manage->setColumnWidth(2, col3_width);
        ui->table_Manage->setColumnWidth(3, col4_width);
        ui->table_Manage->setColumnWidth(4, col5_width);
        ui->table_Manage->setColumnWidth(5, col6_width);
        ui->table_Manage->setColumnWidth(6, col7_width);
    }
    if (ui->table_supplier)
    {
        int table_width = ui->table_supplier->width();
        int col1_width = table_width * 0.05;
        int col2_width = table_width * 0.2375;
        int col3_width = table_width * 0.2375;
        int col4_width = table_width * 0.2375;
        int col5_width = table_width * 0.2375;

        ui->table_supplier->setColumnWidth(0, col1_width);
        ui->table_supplier->setColumnWidth(1, col2_width);
        ui->table_supplier->setColumnWidth(2, col3_width);
        ui->table_supplier->setColumnWidth(3, col4_width);
        ui->table_supplier->setColumnWidth(4, col5_width);
    }
}

void MainWindow::loadProductData()
{
    QSqlQuery query;
    query.prepare("SELECT * FROM Products");

    if (!query.exec()) {
        qDebug() << "Failed to execute query:" << query.lastError();
        return;
    }

    ui->table_Manage->setRowCount(0);

    int row = 0;
    while (query.next()) {
        ui->table_Manage->insertRow(row);
        ui->table_Manage->setItem(row, 0, new QTableWidgetItem(QString::number(row + 1)));
        ui->table_Manage->setItem(row, 1, new QTableWidgetItem(query.value(1).toString()));
        ui->table_Manage->setItem(row, 2, new QTableWidgetItem(query.value(2).toString()));
        ui->table_Manage->setItem(row, 3, new QTableWidgetItem(query.value(3).toString()));
        ui->table_Manage->setItem(row, 4, new QTableWidgetItem(query.value(4).toString()));
        ui->table_Manage->setItem(row, 5, new QTableWidgetItem(query.value(5).toString()));
        ui->table_Manage->setItem(row, 6, new QTableWidgetItem(query.value(6).toString()));
        row++;
    }

    ui->table_supplier->resizeColumnsToContents();
}

void MainWindow::loadSupplierData()
{
    QSqlQuery query;
    query.prepare("SELECT * FROM Supplier");

    if (!query.exec()) {
        qDebug() << "Failed to execute query:" << query.lastError();
        return;
    }

    ui->table_supplier->setRowCount(0);

    int row = 0;
    while (query.next()) {
        ui->table_supplier->insertRow(row);
        ui->table_supplier->setItem(row, 0, new QTableWidgetItem(QString::number(row + 1)));
        ui->table_supplier->setItem(row, 1, new QTableWidgetItem(query.value(1).toString()));
        ui->table_supplier->setItem(row, 2, new QTableWidgetItem(query.value(2).toString()));
        ui->table_supplier->setItem(row, 3, new QTableWidgetItem(query.value(3).toString()));
        ui->table_supplier->setItem(row, 4, new QTableWidgetItem(query.value(4).toString()));
        row++;
    }

    ui->table_supplier->resizeColumnsToContents();
}

// Recalculate table columns whenever the window is resized
void MainWindow::resizeEvent(QResizeEvent *event)
{
    QMainWindow::resizeEvent(event);
    adjustTableColumns();
}

void MainWindow::onSearchBarTextEdited(const QString &text) {
    QMap<QString, QString> filteredMap;

    QStringList filteredKeys = prodNames.keys().filter(text, Qt::CaseInsensitive);

    for (const QString &key : filteredKeys) {
        filteredMap.insert(key, prodNames.value(key));
    }

    populateTableFromMap(ui->table_searchItems, filteredMap);
}

void MainWindow::getProductNamesFromTable(QTableWidget *table,QMap<QString, QString> &productNames, int columnIndex)
{
    int rowCount = table->rowCount();

    for (int row = 0; row < rowCount; ++row) {
        QTableWidgetItem *item = table->item(row, columnIndex);
        QTableWidgetItem *item1 = table->item(row,2);

        if (item && !item->text().isEmpty()) {
            productNames.insert(item1->text(), item->text());
        }
    }
}

void MainWindow::populateTableFromMap(QTableWidget *table, const QMap<QString, QString> &filteredMap)
{
    table->setRowCount(0);

    int row = 0;
    for (auto it = filteredMap.begin(); it != filteredMap.end(); ++it) {
        table->insertRow(row);

        QTableWidgetItem *nameItem = new QTableWidgetItem(it.key());
        table->setItem(row, 0, nameItem);

        QTableWidgetItem *priceItem = new QTableWidgetItem(it.value());
        table->setItem(row, 1, priceItem);

        ++row;
    }
}

void MainWindow::on_table_searchItems_itemDoubleClicked(QTableWidgetItem *item) {
    QTableWidget *selectedTable = ui->table_selectedItems;
    int count = selectedTable->rowCount();
    int row = item->row();


    QString productName = ui->table_searchItems->item(row, 0)->text();

    bool productExists = false;
    for (int i = 0; i < selectedTable->rowCount(); ++i) {
        if (selectedTable->item(i, 1)->text() == productName) {
            productExists = true;

            int currentQuantity = selectedTable->item(i, 2)->text().toInt();
            selectedTable->item(i, 2)->setText(QString::number(currentQuantity + 1));

            double price = selectedTable->item(i, 3)->text().toDouble();
            selectedTable->item(i, 4)->setText(QString::number(price * (currentQuantity + 1)));

            std::cout << "Updated quantity for: " << productName.toStdString() << "\n";
            break;
        }
    }

    if(!productExists){
        QSqlQuery query;
        query.prepare("SELECT * FROM Products WHERE ProductName = :product_name");
        query.bindValue(":product_name", productName);

        if (!query.exec()) {
            QMessageBox::critical(this, "Database Error", query.lastError().text());
            return;
        }

        if (query.next()) {
            QString name = query.value("ProductName").toString();
            double price = query.value("SalePrice").toDouble();

            selectedTable->insertRow(count);
            selectedTable->setItem(count, 0, new QTableWidgetItem(QString::number(count + 1)));
            selectedTable->setItem(count, 1, new QTableWidgetItem(name));
            selectedTable->setItem(count, 2, new QTableWidgetItem(QString::number(1)));
            selectedTable->setItem(count, 3, new QTableWidgetItem(QString::number(price)));
            selectedTable->setItem(count, 4, new QTableWidgetItem(QString::number(price)));

            std::cout << "Product added: " << name.toStdString() << "\n";
        } else {
            QMessageBox::warning(this, "Not Found", "Product details not found in the database.");
        }
    }
    makeQuantityEditable();
}


void MainWindow::on_table_selectedItems_cellChanged(int row, int column)
{
    if (column == 2)
    {
        QTableWidgetItem *quantityItem = ui->table_selectedItems->item(row, 2);
        QTableWidgetItem *priceItem = ui->table_selectedItems->item(row, 3);
        QTableWidgetItem *productNameItem = ui->table_selectedItems->item(row, 1);

        if (!quantityItem || !priceItem || !productNameItem) {
            return;
        }

        QString productName = productNameItem->text();

        QSqlQuery query;
        query.prepare("SELECT Quantity FROM Products WHERE ProductName = :product_name");
        query.bindValue(":product_name", productName);

        if (!query.exec()) {
            QMessageBox::critical(this, "Database Error", query.lastError().text());
            return;
        }

        if (!query.next()) {
            QMessageBox::warning(this, "Not Found", "Product not found in the database: " + productName);
            return;
        }

        int availableQuantity = query.value(0).toInt();

        bool quantityOk, priceOk;
        int quantity = quantityItem->text().toInt(&quantityOk);
        int price = priceItem->text().toInt(&priceOk);

        if (!quantityOk || !priceOk) {
            QMessageBox::warning(this, "Error", "Invalid quantity or price entered.");
            return;
        }

        if (quantity > availableQuantity) {
            QMessageBox::information(this, "Quantity", "Not enough quantity of " + productName + ".");
            return;
        }

        int amount = quantity * price;

        QTableWidgetItem *amountItem = ui->table_selectedItems->item(row, 4);
        if (!amountItem) {
            amountItem = new QTableWidgetItem();
            ui->table_selectedItems->setItem(row, 4, amountItem);
        }
        amountItem->setText(QString::number(amount));
    }
}

void MainWindow::on_btn_payment_clicked()
{
    QTableWidget *selectedTable = ui->table_selectedItems;

    QSqlQuery query;

    for (int row = 0; row < selectedTable->rowCount(); ++row)
    {
        QString ProductName = selectedTable->item(row, 1)->text();
        int Quantity = selectedTable->item(row, 2)->text().toInt();

        query.prepare("UPDATE products SET Quantity = Quantity - :Quantity WHERE ProductName = :ProductName");
        query.bindValue(":Quantity", Quantity);
        query.bindValue(":ProductName", ProductName);

        if (!query.exec()) {
            QMessageBox::critical(this, "Database Error", query.lastError().text());
            return;
        }
    }

    QTableWidgetItem *SubTotalItem = ui->table_Total->item(0, 0);
    QTableWidgetItem *DiscountItem = ui->table_Total->item(1, 0);
    QTableWidgetItem *TotalItem = ui->table_Total->item(2, 0);

    if (!SubTotalItem || !DiscountItem || !TotalItem) {
        qDebug() << "Row is missing one or more items.";
        return;
    }

    bool subTotalOk, discountOk, totalOk;
    double subTotal = SubTotalItem->text().toDouble(&subTotalOk);
    int discount = DiscountItem->text().toInt(&discountOk);
    double total = TotalItem->text().toDouble(&totalOk);

    if (!subTotalOk || !discountOk || !totalOk) {
        qDebug() << "Row has invalid data.";
        return;
    }

    query.prepare("INSERT INTO SaleDetails (Price, Discount, [Sub-Total]) "
                  "VALUES (?, ?, ?)");
    query.addBindValue(total);
    query.addBindValue(discount);
    query.addBindValue(subTotal);

    if (!query.exec()) {
        qDebug() << "Insert failed:" << query.lastError().text();
    } else {
        qDebug() << "Sale details inserted successfully.";
    }

    Receipt *dialog = new Receipt(this);

    connect(this, &MainWindow::sendTableModel, dialog, &Receipt::populateTable);

    emit sendTableModel(ui->table_selectedItems->model());

    dialog->exec();

    QMessageBox::information(this, "Success", "Payment made and quantities updated successfully!");
    selectedTable->setRowCount(0);    // Clear the table after payment
    ui->table_Total->setItem(0, 0, new QTableWidgetItem("0"));
    ui->table_Total->setItem(1, 0, new QTableWidgetItem("0"));
    ui->table_Total->setItem(2, 0, new QTableWidgetItem("0"));

}

void MainWindow::on_btn_newSupplier_clicked()
{
    AddSupplier *dialog = new AddSupplier(this);
    connect(dialog, &AddSupplier::supplierAdded, this, &MainWindow::loadSupplierData);
    dialog->exec(); // Opens the dialog as a modal window
}

void MainWindow::on_table_supplier_itemActivated(QTableWidgetItem *item)
{
    bool isItemSelected = item;
    ui->btn_editSupplier->setEnabled(isItemSelected);
    ui->btn_deleteSupplier->setEnabled(isItemSelected);
}

void MainWindow::on_btn_editSupplier_clicked() {
    AddSupplier *dialog = new AddSupplier(this);

    connect(dialog, &AddSupplier::supplierAdded, this, &MainWindow::loadSupplierData);

    connect(this, &MainWindow::editSupplier, dialog, &AddSupplier::fillLineEdits);

    emit editSupplier(ui->table_supplier);

    qDebug() << "Signal emitted: editSupplier";

    dialog->exec();
}

void MainWindow::on_btn_deleteSupplier_clicked()
{
    int row = ui->table_supplier->currentRow();
    if (row == -1) {
        QMessageBox::warning(this, "Selection Error", "No row selected.");
        return;
    }

    QString name = ui->table_supplier->item(row, 1)->text();

    QMessageBox::StandardButton reply;
    reply = QMessageBox::question(this, "Confirm Deletion",
                                  "Are you sure you want to delete the supplier: " + name + "?",
                                  QMessageBox::Yes | QMessageBox::No);
    if (reply != QMessageBox::Yes) {
        return;
    }

    // Perform the SQL DELETE query
    QSqlQuery query;
    query.prepare("DELETE FROM Supplier WHERE SupplierName = :name");
    query.bindValue(":name", name);

    if (!query.exec()) {
        QMessageBox::critical(this, "Database Error", "Failed to delete supplier: " + query.lastError().text());
        return;
    }

    ui->table_supplier->removeRow(row);

    QMessageBox::information(this, "Success", "Supplier deleted successfully.");
    loadSupplierData();
}

void MainWindow::on_pushButton_3_clicked()
{
    addProduct *dialog = new addProduct(this);
    connect(dialog, &addProduct::productAdded, this, &MainWindow::loadProductData);
    dialog->exec();
}

void MainWindow::on_btn_deleteProd_clicked()
{
    int row = ui->table_Manage->currentRow();
    if (row == -1) {
        QMessageBox::warning(this, "Selection Error", "No row selected.");
        return;
    }

    QString name = ui->table_Manage->item(row, 2)->text();

    QMessageBox::StandardButton reply;
    reply = QMessageBox::question(this, "Confirm Deletion",
                                  "Are you sure you want to delete the product: " + name + "?",
                                  QMessageBox::Yes | QMessageBox::No);
    if (reply != QMessageBox::Yes) {
        return;
    }

    // Perform the SQL DELETE query
    QSqlQuery query;
    query.prepare("DELETE FROM Products WHERE ProductName = :name");
    query.bindValue(":name", name);

    if (!query.exec()) {
        QMessageBox::critical(this, "Database Error", "Failed to delete Product: " + query.lastError().text());
        return;
    }

    ui->table_Manage->removeRow(row);

    QMessageBox::information(this, "Success", "Product deleted successfully.");
    loadProductData();
}

void MainWindow::on_btn_editProd_clicked()
{
    addProduct *dialog = new addProduct(this);

    connect(dialog, &addProduct::productAdded, this, &MainWindow::loadProductData);

    connect(this, &MainWindow::editProduct, dialog, &addProduct::fillLineEdits);

    emit editProduct(ui->table_Manage);

    qDebug() << "Signal emitted: editProduct";

    dialog->exec();
}

void MainWindow::on_table_Manage_itemActivated(QTableWidgetItem *item)
{
    bool isItemSelected = item;
    ui->btn_editProd->setEnabled(isItemSelected);
    ui->btn_deleteProd->setEnabled(isItemSelected);
}

void MainWindow::updateTotalAmount()
{
    double totalAmount = 0;
    int Subtotal = 0;

    if (!ui->table_selectedItems || !ui->table_Total) return;

    ui->table_selectedItems->blockSignals(true);
    ui->table_Total->blockSignals(true);

    for (int row = 0; row < ui->table_selectedItems->rowCount(); ++row) {
        QTableWidgetItem *item = ui->table_selectedItems->item(row, 4);
        if (!item) continue;

        bool ok;
        int value = item->text().toInt(&ok);
        if (ok) {
            Subtotal += value;
        }
    }

    if (!ui->table_Total->item(0, 0)) {
        ui->table_Total->setItem(0, 0, new QTableWidgetItem());
    }

    if(ui->table_Total->item(0,0)){
        ui->table_Total->item(0, 0)->setText(QString::number(Subtotal));
    }

    if (!ui->table_Total->item(2, 0)) {
        ui->table_Total->setItem(2, 0, new QTableWidgetItem());
    }

    totalAmount = Subtotal * (100 - ui->table_Total->item(1,0)->text().toDouble())/100;

    if(ui->table_Total->item(2,0)){
        ui->table_Total->item(2, 0)->setText(QString::number(totalAmount));
    }

    ui->table_selectedItems->blockSignals(false);
    ui->table_Total->blockSignals(false);
}

void MainWindow::on_btn_totalAmount_clicked()
{
    int GrandTotal = ui->table_Total->item(0,0)->text().toInt()
                     * (100 - ui->table_Total->item(1,0)->text().toInt())/100;
    QTableWidgetItem *item = new QTableWidgetItem(QString::number(GrandTotal));
    item->setTextAlignment(Qt::AlignRight);
    ui->table_Total->setItem(2, 0, item);

}

void MainWindow::on_btn_discount_clicked()
{
    numpadValue.clear();
    numpadDock->setVisible(true);
}

void MainWindow::setupNumpad() {
    QWidget *numpadWidget = new QWidget(this);
    QGridLayout *layout = new QGridLayout(numpadWidget);

    QLineEdit *lineEdit = new QLineEdit(this);
    lineEdit->setReadOnly(true);
    layout->addWidget(lineEdit, 0, 0, 1, 3);

    // Making numpad buttons
    QVector<QPushButton *> buttons;
    QStringList buttonLabels = {"7", "8", "9", "4", "5", "6", "1", "2", "3", "Clear", "0", "Enter"};

    for (int i = 0; i < buttonLabels.size(); ++i) {
        QPushButton *button = new QPushButton(buttonLabels[i], this);
        buttons.append(button);

        if (buttonLabels[i] == "Clear") {
            connect(button, &QPushButton::clicked, this, [lineEdit, this]() {
                numpadValue.clear();
                lineEdit->clear();
            });
        } else if (buttonLabels[i] == "Enter") {
            connect(button, &QPushButton::clicked, this, [this]() {
                if (!numpadValue.isEmpty()) {
                    if(numpadValue.toInt() < 100){
                        QTableWidgetItem *item = new QTableWidgetItem(QString::number(numpadValue.toInt()));
                        item->setTextAlignment(Qt::AlignRight);
                        ui->table_Total->setItem(1, 0, item);
                        numpadDock->setVisible(false); // Hide the numpad
                    }else{
                        QMessageBox::critical(this, "Invalid Entry", "The discount entry is either empty or greater than 100.");
                    }
                }
            });
        } else {
            connect(button, &QPushButton::clicked, this, [button, lineEdit, this]() {
                numpadValue += button->text();
                lineEdit->setText(numpadValue);
            });
        }
    }

    for (int i = 0; i < buttons.size(); ++i) {
        int row = (i / 3) + 1;
        int col = i % 3;
        layout->addWidget(buttons[i], row, col);
    }

    numpadWidget->setLayout(layout);

    numpadDock->setWidget(numpadWidget);
    numpadDock->setFloating(true);
    numpadDock->setVisible(false);
    addDockWidget(Qt::RightDockWidgetArea, numpadDock);
}

void MainWindow::handleNumpadInput()
{
    if (!numpadValue.isEmpty()) {
        int number = numpadValue.toInt();
        QTableWidgetItem *item = new QTableWidgetItem(QString::number(number));
        ui->table_Total->setItem(1, 0, item);
    }

    numpadDock->setVisible(false);
}

void MainWindow::on_btn_voidOrder_clicked()
{
    while (ui->table_selectedItems->rowCount() > 0) {
        ui->table_selectedItems->removeRow(0);
    }
    updateTotalAmount();
}


void MainWindow::on_btn_delete_clicked()
{
    QList<QTableWidgetItem *> selectedItems = ui->table_selectedItems->selectedItems();
    if (!selectedItems.isEmpty()) {
        int row = selectedItems.first()->row();
        ui->table_selectedItems->removeRow(row);
    }
    updateTotalAmount();
}

void MainWindow::makeQuantityEditable()
{
    int editableColumn = 2;

    for (int row = 0; row < ui->table_selectedItems->rowCount(); ++row) {
        for (int col = 0; col < ui->table_selectedItems->columnCount(); ++col) {
            QTableWidgetItem *item = ui->table_selectedItems->item(row, col);
            if (!item) {
                item = new QTableWidgetItem();
                ui->table_selectedItems->setItem(row, col, item);
            }

            if (col == editableColumn) {
                item->setFlags(item->flags() | Qt::ItemIsEditable);
            } else {
                item->setFlags(item->flags() & ~Qt::ItemIsEditable);
            }
        }
    }
}

void MainWindow::on_btn_compSave_clicked()
{
    QString textCName = ui->lineEdit_CName->text();
    QString textCDistrict = ui->lineEdit_CDistrict->text();
    QString textCStreetName = ui->textEdit_CStreetName->toPlainText();
    QString textCCity = ui->lineEdit_CCity->text();
    QString textCPhoneNo = ui->lineEdit_CPhoneNo->text();
    QString textCPostal = ui->lineEdit_CPostalCode->text();
    QString textCCountry = ui->lineEdit_CCountry->text();
    QString textCState = ui->lineEdit_CState->text();
    QString textCEmail = ui->lineEdit_CEmail->text();

    QSqlQuery query;

    query.prepare("INSERT INTO CompDetails (CompanyName, StName, District, Pst_Code, City, State, Country, PhoneNo, Email) "
                  "VALUES (:compname, :street, :district, :postal, :city, :state, :country, :phoneno, :email)");
    query.bindValue(":compname", textCName);
    query.bindValue(":street", textCStreetName);
    query.bindValue(":district", textCDistrict);
    query.bindValue(":postal", textCPostal);
    query.bindValue(":city", textCCity);
    query.bindValue(":state", textCState);
    query.bindValue(":country", textCCountry);
    query.bindValue(":phoneno", textCPhoneNo);
    query.bindValue(":email", textCEmail);

    if (!query.exec()) {
        qDebug() << "Insertion failed: " << query.lastError().text();
    } else {
        qDebug() << "Data inserted successfully!";
    }

    QMessageBox::information(this, "Previous Records", "To check previous records open the Database.");
}

