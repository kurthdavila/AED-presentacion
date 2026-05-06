
#include "Table_gui.h"

DynamicTableWindow::DynamicTableWindow(QWidget *parent)
    : QMainWindow(parent)
{
    s_matrix = new SparseMatrix<QString>(100, 100);
    setupUI();
    initializeTable();
}

DynamicTableWindow::~DynamicTableWindow()
{
    delete s_matrix;
}

void DynamicTableWindow::setupUI()
{
    QWidget *centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    QVBoxLayout *mainLayout = new QVBoxLayout(centralWidget);

    //Menu
    QMenuBar *menuBar = new QMenuBar(this);
    setMenuBar(menuBar);

    QMenu *menuOperations = menuBar->addMenu("Operaciones");
    QAction *actDeleteRow = menuOperations->addAction("Eliminar fila seleccionada");
    QAction *actDeleteCol = menuOperations->addAction("Eliminar columna seleccionada");
    connect(actDeleteRow, &QAction::triggered, this, &DynamicTableWindow::deleteSelectedRow);
    connect(actDeleteCol, &QAction::triggered, this, &DynamicTableWindow::deleteSelectedColumn);

    QMenu *menuAgg = menuBar->addMenu("Agregaciones");
    QAction *actSumRow = menuAgg->addAction("Sumar fila...");
    QAction *actSumCol = menuAgg->addAction("Sumar columna...");
    QAction *actAvgRow = menuAgg->addAction("Promedio fila...");
    QAction *actAvgCol = menuAgg->addAction("Promedio columna...");

    connect(actSumRow, &QAction::triggered, this, &DynamicTableWindow::sumRow);
    connect(actSumCol, &QAction::triggered, this, &DynamicTableWindow::sumColumn);
    connect(actAvgRow, &QAction::triggered, this, &DynamicTableWindow::avgRow);
    connect(actAvgCol, &QAction::triggered, this, &DynamicTableWindow::avgColumn);

    //Tabla
    table = new QTableWidget(this);
    table->setSelectionBehavior(QAbstractItemView::SelectItems);
    table->setSelectionMode(QAbstractItemView::SingleSelection);
    connect(table, &QTableWidget::cellChanged, this, &DynamicTableWindow::onCellChanged);

    //Panel
    QWidget *controlPanel = new QWidget(this);
    QHBoxLayout *controlLayout = new QHBoxLayout(controlPanel);
    btnAddRow = new QPushButton("Añadir Fila", this);
    btnAddColumn = new QPushButton("Añadir Columna", this);
    btnRemoveRow = new QPushButton("Eliminar Fila (última)", this);
    btnRemoveColumn = new QPushButton("Eliminar Columna (última)", this);
    controlLayout->addWidget(btnAddRow);
    controlLayout->addWidget(btnAddColumn);
    controlLayout->addWidget(btnRemoveRow);
    controlLayout->addWidget(btnRemoveColumn);
    controlLayout->addStretch();

    lblStatus = new QLabel("Listo", this);

    mainLayout->addWidget(controlPanel);
    mainLayout->addWidget(table);
    mainLayout->addWidget(lblStatus);

    connect(btnAddRow, &QPushButton::clicked, this, &DynamicTableWindow::addRow);
    connect(btnAddColumn, &QPushButton::clicked, this, &DynamicTableWindow::addColumn);
    connect(btnRemoveRow, &QPushButton::clicked, this, &DynamicTableWindow::removeRow);
    connect(btnRemoveColumn, &QPushButton::clicked, this, &DynamicTableWindow::removeColumn);
}

void DynamicTableWindow::initializeTable()
{
    int row_size = 100;
    int col_size = 100;
    table->setRowCount(row_size);
    table->setColumnCount(col_size);

    QStringList headers;
    for(int i = 0; i < col_size; i++) {
        headers << QString("C%1").arg(i + 1);
    }
    table->setHorizontalHeaderLabels(headers);

    for(int i = 0; i < row_size; i++) {
        table->setVerticalHeaderItem(i, new QTableWidgetItem(QString("F%1").arg(i + 1)));
    }

    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
}

bool DynamicTableWindow::isValidNumber(const QString &text)
{
    bool ok;
    text.toDouble(&ok);
    return ok;
}


QString DynamicTableWindow::getCellValue(int row, int col)
{
    Node<QString> *node = s_matrix->findNode(row, col);
    if (!node){
        return "";
    }

    QString text = node->data;
    return text;

}



void DynamicTableWindow::onCellChanged(int row, int column)
{
    QTableWidgetItem *item = table->item(row, column);
    if (!item) return;
    QString text = item->text();

    if (text.isEmpty()) {
        s_matrix->deleteNode(row, column);
        lblStatus->setText(QString("Celda [%1,%2] eliminada").arg(row+1).arg(column+1));
    } else {
        s_matrix->insertOrReplaceNode(text, row, column);
        lblStatus->setText(QString("Celda [%1,%2] actualizada a: %3").arg(row+1).arg(column+1).arg(text));
     //    if (text.startsWith('=')) {
     //    }
    }
}

void DynamicTableWindow::addRow()
{
    int currentRows = table->rowCount();
    table->setRowCount(currentRows + 1);
    table->setVerticalHeaderItem(currentRows, new QTableWidgetItem(QString("Fila %1").arg(currentRows + 1)));
    lblStatus->setText(QString("Fila %1 añadida").arg(currentRows + 1));
}

void DynamicTableWindow::addColumn()
{
    int currentCols = table->columnCount();
    table->setColumnCount(currentCols + 1);
    table->setHorizontalHeaderItem(currentCols, new QTableWidgetItem(QString("Col %1").arg(currentCols + 1)));
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    lblStatus->setText(QString("Columna %1 añadida").arg(currentCols + 1));
}

void DynamicTableWindow::removeRow()
{
    if (table->rowCount() > 1) {
        int currentRows = table->rowCount();
        table->removeRow(currentRows - 1);
        s_matrix->deleteRow(currentRows - 1);
        lblStatus->setText(QString("Fila %1 eliminada").arg(currentRows));
    } else {
        lblStatus->setText("No se puede eliminar la última fila");
    }
}

void DynamicTableWindow::removeColumn()
{
    if (table->columnCount() > 1) {
        int currentCols = table->columnCount();
        table->removeColumn(currentCols - 1);
        s_matrix->deleteCol(currentCols - 1);
        lblStatus->setText(QString("Columna %1 eliminada").arg(currentCols));
        table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    } else {
        lblStatus->setText("No se puede eliminar la última columna");
    }
}

void DynamicTableWindow::deleteSelectedRow()
{
    QList<QTableWidgetSelectionRange> ranges = table->selectedRanges();
    if (ranges.isEmpty()) {
        QMessageBox::information(this, "Info", "Selecciona una celda en la fila a eliminar");
        return;
    }
    int row = ranges.first().topRow();
    s_matrix->deleteRow(row);
    for (int c = 0; c < table->columnCount(); c++) {
        QTableWidgetItem *item = table->item(row, c);
        if (item) item->setText("");
    }
    lblStatus->setText(QString("Fila %1 eliminada (matriz dispersa)").arg(row+1));
}

void DynamicTableWindow::deleteSelectedColumn()
{
    QList<QTableWidgetSelectionRange> ranges = table->selectedRanges();
    if (ranges.isEmpty()) {
        QMessageBox::information(this, "Info", "Selecciona una celda en la columna a eliminar");
        return;
    }
    int col = ranges.first().leftColumn();
    s_matrix->deleteCol(col);
    for (int r = 0; r < table->rowCount(); r++) {
        QTableWidgetItem *item = table->item(r, col);
        if (item) item->setText("");
    }
    lblStatus->setText(QString("Columna %1 eliminada (matriz dispersa)").arg(col+1));
}


void DynamicTableWindow::sumRow()
{
    QList<QTableWidgetSelectionRange> ranges = table->selectedRanges();
    if (ranges.isEmpty()) {
        QMessageBox::information(this, "Info", "Selecciona una celda en la fila a sumar");
        return;
    }

    int row = ranges.first().topRow();
    double intsum = 0;
    QString strsum ="";
    for (int c = 0; c < table->columnCount(); c++) {
        if(isValidNumber(getCellValue(row, c))){
         intsum += getCellValue(row, c).toDouble(nullptr);
        }else{
            strsum += getCellValue(row, c);
        }
    }
    QMessageBox::information(this, "Suma fila", QString("Suma fila %1: %2").arg(row+1).arg(QString::number(intsum, 'f', 2)+strsum));
}

void DynamicTableWindow::sumColumn()
{
    QList<QTableWidgetSelectionRange> ranges = table->selectedRanges();
    if (ranges.isEmpty()) {
        QMessageBox::information(this, "Info", "Selecciona una celda en la columna a sumar");
        return;
    }

    int col = ranges.first().leftColumn();
    double intsum = 0;
    QString strsum ="";
    for (int r = 0; r < table->rowCount(); r++) {
        if(isValidNumber(getCellValue(r,col))){
            intsum += getCellValue(r,col).toDouble(nullptr);
        }else{
            strsum += getCellValue(r,col);
        }
    }
    QMessageBox::information(this, "Suma columna", QString("Suma columna %1: %2").arg(col+1).arg(QString::number(intsum, 'f', 2)+strsum));
}


void DynamicTableWindow::avgRow()
{
    QList<QTableWidgetSelectionRange> ranges = table->selectedRanges();
    if (ranges.isEmpty()) {
        QMessageBox::information(this, "Info", "Selecciona una celda en la fila a promediar");
        return;
    }
    int row = ranges.first().topRow();
    double sum = 0;
    int count = 0;
    for (int c = 0; c < table->columnCount(); c++) {
        double val = getCellValue(row, c).toDouble(nullptr);
        sum += val;
        if (val != 0) count++;
    }
    double avg = (count == 0) ? 0 : sum / count;
    QMessageBox::information(this, "Promedio fila", QString("Promedio fila %1: %2").arg(row+1).arg(avg));
}

void DynamicTableWindow::avgColumn()
{
    QList<QTableWidgetSelectionRange> ranges = table->selectedRanges();
    if (ranges.isEmpty()) {
        QMessageBox::information(this, "Info", "Selecciona una celda en la columna a promediar");
        return;
    }
    int col = ranges.first().leftColumn();
    double sum = 0;
    int count = 0;
    for (int r = 0; r < table->rowCount(); r++) {
        double val = getCellValue(r,col).toDouble(nullptr);
        sum += val;
        if (val != 0) count++;
    }
    double avg = (count == 0) ? 0 : sum / count;
    QMessageBox::information(this, "Promedio columna", QString("Promedio columna %1: %2").arg(col+1).arg(avg));
}
