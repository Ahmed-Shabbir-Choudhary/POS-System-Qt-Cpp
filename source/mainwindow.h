#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTableWidget>
#include <QDockWidget>
#include <QPushButton>
#include <QStringList>
#include <QMap>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE


class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

signals:
    void editSupplier(QTableWidget *table);
    void editProduct(QTableWidget *table);
    void sendTableModel(QAbstractItemModel *model);

protected:
    void resizeEvent(QResizeEvent *event) override; // Handles window resizing

private slots:
    void loadSupplierData();

    void loadProductData();

    void on_table_searchItems_itemDoubleClicked(QTableWidgetItem *item);

    void on_table_selectedItems_cellChanged(int row, int column);

    void on_btn_payment_clicked();

    void on_btn_newSupplier_clicked();

    void on_table_supplier_itemActivated(QTableWidgetItem *item);

    void on_btn_editSupplier_clicked();

    void on_btn_deleteSupplier_clicked();

    void on_pushButton_3_clicked();

    void on_btn_deleteProd_clicked();

    void on_btn_editProd_clicked();

    void on_table_Manage_itemActivated(QTableWidgetItem *item);

    void updateTotalAmount();

    void on_btn_totalAmount_clicked();

    void handleNumpadInput();

    void on_btn_discount_clicked();

    void on_btn_voidOrder_clicked();

    void on_btn_delete_clicked();

    void on_btn_compSave_clicked();

private:
    Ui::MainWindow *ui;
    void adjustTableColumns();
    void onSearchBarTextEdited(const QString &text);
    void populateTableFromMap(QTableWidget *table, const QMap<QString, QString> &filteredMap);
    void getProductNamesFromTable(QTableWidget *table, QMap<QString, QString> &productNames, int columnIndex);
    QMap<QString, QString> prodNames;
    QDockWidget *numpadDock;
    QString numpadValue;
    void setupNumpad();
    void makeQuantityEditable();
};

#endif // MAINWINDOW_H
