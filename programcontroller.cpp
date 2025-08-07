#include "programcontroller.h"


ProgramController::ProgramController(DatabaseModel *a, MainWindow *b) : dbModel(a), mainWind(b)
{
    State::mapTableActivation[TableCities] = NotActivated;
    State::mapTableActivation[TableWeather] = NotActivated;

    connect(dbModel, &DatabaseModel::signalShowStatusBarmes, mainWind, &MainWindow::slotShowStatusBar);// статусбар

    connect(mainWind, &MainWindow::signalToolBarActionButton, this, &ProgramController::slotToolBarActionButton);
    connect(mainWind, &MainWindow::signalTableActionButton, this, &ProgramController::slotTableActionButton);

    connect(mainWind, &MainWindow::signalSpinBoxValue, this, &ProgramController::slotSpinBoxValue);
    connect(mainWind, &MainWindow::signalTabActivated, this, &ProgramController::slotTabActivated);
    connect(mainWind, &MainWindow::signalSearchTerm, this, &ProgramController::slotSearchTerm);
    connect(mainWind, &MainWindow::signalRelightFoundRow, this, &ProgramController::slotRelightFoundRow);
    connect(mainWind, &MainWindow::signalUpdateFilter, this, &ProgramController::slotUpdateFilter);

    dbModel->connectDataBase();

    ProgramController::mapToolBarActionButton[PreviousPage] = &ProgramController::prevButton;
    ProgramController::mapToolBarActionButton[NextPage] = &ProgramController::nextButton;

}

void ProgramController::connectTableWithModel()
{

    QStandardItemModel *model = dbModel->getModel();
    mainWind->showModel(model);
}

typedef void (ProgramController::*StateFunction)();
QHash  <ActionState, StateFunction> ProgramController::mapToolBarActionButton={};

void ProgramController::prevButton()
{
    dbModel->buttonPrev();
    setCurrentPageForWindow();
    connectTableWithModel();


}
void ProgramController::nextButton()
{
    dbModel->buttonNext();
    setCurrentPageForWindow();
    connectTableWithModel();

}

int ProgramController::currentPageFromModel() const
{
    return dbModel->getCurrentPage();
}

int ProgramController::totalPagesFromModel() const
{
    return dbModel->getTotalPages();
}

void ProgramController::setCurrentPageForWindow()
{
    mainWind->setCurrentPage(currentPageFromModel());
}

void ProgramController::setTotalPagesForWindow()
{
    mainWind->setTotalPages(totalPagesFromModel());
}

void ProgramController::setCurrentPageForDB(int page)
{
    dbModel->setCurrentPage(page);
    connectTableWithModel();
}

void ProgramController::selectTable(Table state)
{

    dbModel->updateSelectedTable(state);
    setTotalPagesForWindow();
    connectTableWithModel();
    vector_light_row = dbModel->countRows(state);

    mainWind->setTotalFoundRows(vector_light_row.size());
    // setCurrentPageForWindow();
    //emit dbModel->signalShowStatusBarmes("Успешно");

}

void ProgramController::updateTableModel(Table state)
{
    dbModel->updateSelectedTable(state);
    connectTableWithModel();
}

void ProgramController::search(const QString& searchTerm)////////////////////////////////////////////////////////////////////////////
{

    vector_light_row = dbModel->searchTerm(searchTerm);

    if (vector_light_row.isEmpty())
    {
        // setCurrentFoundRowForWindow(1);
        mainWind->setTotalFoundRows(0);
        emit dbModel->signalShowStatusBarmes("Элемент не найден");
        return;
    }
    int quantity = vector_light_row.size();
    setCurrentFoundRowForWindow(1);
    //setTotalPagesForWindow();
    mainWind->setTotalFoundRows(quantity);
    emit dbModel->signalShowStatusBarmes("Найдено "+QString::number(quantity)+" элементов");
    connectTableWithModel();


}

void ProgramController::setCurrentFoundRowForWindow(int index)
{

    int row = vector_light_row [index-1] % dbModel->getItemsPerPage();
    int page = vector_light_row [index-1] / dbModel->getItemsPerPage() + 1;

    if (row==0)
    {
        row = 15;
        page--;
    }

    int modelPage = currentPageFromModel();
    if (modelPage != page )
    {
        setCurrentPageForDB(page);
        setCurrentPageForWindow();
    }
    mainWind->highlightRow(row-1);
}

void ProgramController::setFilterForDB(Table state, const QMap<int, QPair<QString, StringMatchType>> &textFilters,
                                                const QMap<int, QPair<int, int>> &numberFilters)
{
    vector_light_row = dbModel->setFilter(state, textFilters, numberFilters);
    if (vector_light_row.isEmpty())
    {
        setTotalPagesForWindow();
        emit dbModel->signalShowStatusBarmes("Элемент не найден");
        return;
    }
    int quantity = vector_light_row.size();
    // setCurrentFoundRowForWindow(1);
    setTotalPagesForWindow();
    mainWind->setTotalFoundRows(quantity);
    emit dbModel->signalShowStatusBarmes("Найдено "+QString::number(quantity)+" элементов");

}
