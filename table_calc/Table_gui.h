#ifndef DYNAMICTABLEWINDOW_H
#define DYNAMICTABLEWINDOW_H

#include <QMainWindow>
#include <QTableWidget>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMenuBar>
#include <QMenu>
#include <QAction>
#include <QInputDialog>
#include <QMessageBox>
#include <QLabel>
#include <QLineEdit>
#include <QSpinBox>
#include <QHeaderView>
#include <QDebug>
#include <QRegularExpression>
#include <stack>
#include "SparseMatrix.h"

using namespace std;

class DynamicTableWindow : public QMainWindow
{
    Q_OBJECT

public:
    DynamicTableWindow(QWidget *parent = nullptr);
    ~DynamicTableWindow();

private slots:
    void addRow();
    void addColumn();
    void removeRow();
    void removeColumn();
    void onCellChanged(int row, int column);
    void deleteSelectedRow();
    void deleteSelectedColumn();
    //void deleteRange();
    void sumRow();
    void sumColumn();
    //void sumRange();
    void avgRow();
    void avgColumn();
    //void avgRange();
    //void maxRange();
    //void minRange();

private:
    void setupUI();
    void initializeTable();
    bool isValidNumber(const QString &text);
    //double evaluateFormula(const QString &formula, int currentRow, int currentCol);
    QString getCellValue(int row, int col);
    //void updateAllFormulas();
    //QString getCellReference(int row, int col);
    //std::pair<int, int> parseReference(const QString &ref);

    QTableWidget *table;
    QPushButton *btnAddRow;
    QPushButton *btnAddColumn;
    QPushButton *btnRemoveRow;
    QPushButton *btnRemoveColumn;
    QSpinBox *spinRows;
    QSpinBox *spinCols;
    QLabel *lblStatus;
    SparseMatrix<QString> *s_matrix;
};

#endif // DYNAMICTABLEWINDOW_H