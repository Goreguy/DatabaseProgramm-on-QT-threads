#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <programcontroller.h>



MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow)
{

    State::initializeProperties();
    mapStateTable[TableCities] = "Список городов";
    mapStateTable[TableWeather] = "История погоды";

    ui->setupUi(this);
    layout = createLayout();
    createMenuAndToolBar(layout);
    tableView = createTableView(layout);
}

void MainWindow::showModel(QStandardItemModel* model)
{

    tableView->setModel(model);

}

QTableView* MainWindow::createTableView(QGridLayout* mainLayout)
{
    QTableView* tableV = new QTableView(this);
    mainLayout->addWidget(tableV);

    tableV->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    tableV->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    tableV->verticalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    tableV->setEditTriggers(QAbstractItemView::NoEditTriggers);
    tableV->setSelectionBehavior(QAbstractItemView::SelectRows); // выделять строки целиком
    tableV->setSelectionMode(QAbstractItemView::MultiSelection);
    return tableV;
}

QGridLayout* MainWindow::createLayout()
{
    QGridLayout* layG = new QGridLayout(this);
    ui->centralwidget->setLayout(layG);
    return layG;
}

void MainWindow::showMessageStatusBar(const QString & text)
{
    ui->statusbar->showMessage(text);
}

void MainWindow::setCurrentPage(int page)
{
    QAction * button1 = tabWidget->currentWidget()->findChild<QAction*>("\u2190");
    button1->setEnabled(true);
    if(page == 1 )
    {
        button1->setEnabled(false);
    }
    QSpinBox* pageSpinBox = tabWidget->currentWidget()->findChild<QSpinBox*>("pageSpinBox");
    pageSpinBox->setValue(page);
}

void MainWindow::setTotalPages(int pages)
{

    QAction * button1 = tabWidget->currentWidget()->findChild<QAction*>("\u2190");
    QAction * button2 = tabWidget->currentWidget()->findChild<QAction*>("\u2192");
    //button1->setEnabled(true);
    button2->setEnabled(true);
    QSpinBox* pageSpinBox = tabWidget->currentWidget()->findChild<QSpinBox*>("pageSpinBox");
    QLabel* pageInfoLabel = tabWidget->currentWidget()->findChild<QLabel*>("totalPageLabel");
    if (pages == 0)
    {
        pageSpinBox->setRange(0,pages);
        pageInfoLabel->setText(QString(" из %1")
                                   .arg(pages));
        button1->setEnabled(false);
        button2->setEnabled(false);
        return;
    }
    button1->setEnabled(false);
    pageInfoLabel->setText(QString(" из %1")
                               .arg(pages));
    pageSpinBox->setRange(1,pages);
}

void MainWindow::setTotalFoundRows(int number)
{
    QLabel* searchInfoLabel = tabWidget->currentWidget()->findChild<QLabel*>("searchInfoLabel");
    QSpinBox* searchSpinBox = tabWidget->currentWidget()->findChild<QSpinBox*>("searchSpinBox");
    searchSpinBox->setEnabled(true);
    if (number == 0)
    {
        searchInfoLabel->setText(QString(" "));
        searchSpinBox->setEnabled(false);
        return;
    }

    searchInfoLabel->setText(QString("%1")
                               .arg(number));
    searchSpinBox->setRange(1,number);
}

int MainWindow::getCurrentPage()
{
    QSpinBox* pageSpinBox = tabWidget->currentWidget()->findChild<QSpinBox*>("pageSpinBox");
    int page = pageSpinBox->value();
    return page;
}

void MainWindow::highlightRow(int row)
{
    QItemSelectionModel *selectionModel = tableView->selectionModel();
    tableView->clearSelection();
    QModelIndex index = tableView->model()->index(row, 0); // Индекс строки в первой колонке
    tableView->selectRow(index.row());
    selectionModel->select(index, QItemSelectionModel::Select | QItemSelectionModel::Rows);
}

MainWindow::~MainWindow()
{
    delete ui;
}




