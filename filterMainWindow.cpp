#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <programcontroller.h>


void MainWindow::createFilter(QToolBar* toolB, Table& stateTablename )
{
    QPushButton * button = new QPushButton("Фильтр", toolB);
    button->setObjectName("filter");
    toolB->addWidget(button);

    FilterDialog *filterDialog = new FilterDialog(State::mapTableProperties[stateTablename], button);
    filterDialog->setObjectName("setFilter");

    connect(button, &QPushButton::clicked, filterDialog, &FilterDialog::slotOpenFilterDialog);
    connect(filterDialog, &FilterDialog::signalApplyFilters, this, &MainWindow::slotApplyFilters);

}

