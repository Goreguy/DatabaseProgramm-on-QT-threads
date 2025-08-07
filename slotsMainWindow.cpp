#include <mainwindow.h>
#include "ui_mainwindow.h"
#include <databasemodel.h>
#include <State.h>


void MainWindow::slotShowStatusBar(const QString & text)
{
    showMessageStatusBar(text);
}

void MainWindow::slotToolBarActionClicked()
{
    ActionState state = State::mapToolBarButtonState[sender()];
    emit signalToolBarActionButton(state);
}

void MainWindow::slotTableActionClicked()
{
    Table state = State::mapTableButtonState[sender()];
    QString button = mapStateTable[state];
    QAction *action = this->findChild<QAction*>(button);
    action->setEnabled(false);

    createNewTab(tabWidget, state);
    emit signalTableActionButton(state);
    showMessageStatusBar("Успешно загружено");///////////////////////////

}

void MainWindow::slotMainSpinBoxValueChange()
{
    int page = getCurrentPage();
    emit signalSpinBoxValue(page);
}

void MainWindow::slotSearchValueChanged(int index)
{
    if (index == 0) return;
    emit signalRelightFoundRow(index);
}

void MainWindow::slotTabActiv(int index)
{

    if(index<0)
    {
        emit signalTabActivated(NonTable);
        return;
    }
    Table state = indexTabs[index];
    emit signalTableActionButton(state);

    int page = getCurrentPage();
    emit signalSpinBoxValue(page);

    if(indexTabs.size()!=0) tabWidget->setCurrentIndex(index);



    // QPushButton * button = tabWidget->currentWidget()->findChild<QPushButton*>("filter");
    // FilterDialog *filterDialog = button->findChild<FilterDialog *>("setFilter");
    // emit filterDialog->signalRepeatedApplyFilters();////////////////////////////////////////////////////////////////////////////////////

    if(State::mapTableActivation[indexTabs[index]] == Activated)
    {
        QLineEdit* searchBar = tabWidget->currentWidget()->findChild<QLineEdit*>("searchBar");
        emit searchBar->QLineEdit::returnPressed();
    }


}

void MainWindow::slotCloseTab(int index)
{
    State::mapTableActivation[indexTabs[index]] = NotActivated;
    QWidget* widgetToDelete = tabWidget->widget(index)->findChild<QWidget*>();
    int numberTabs = indexTabs.size();

    QString button = mapStateTable[indexTabs[index]];
    QAction *action = this->findChild<QAction*>(button);
    action->setEnabled(true);

    if(index == numberTabs-1)
    {
        if (widgetToDelete != nullptr)
        {
            delete widgetToDelete;
        }
        tabWidget->removeTab(index);
        indexTabs.pop_back();

        return;
    }

    if (widgetToDelete != nullptr)
    {
        delete widgetToDelete;
    }

    for (int i = 0; i<numberTabs; i++ )
    {
        indexTabs[i] = indexTabs[i+1];
    }
    tabWidget->removeTab(index);
    indexTabs.pop_back();

}

void MainWindow::slotSearch()
{
    tableView->setEnabled(false);
    tabWidget->setEnabled(false);
    QPushButton * button = tabWidget->currentWidget()->findChild<QPushButton*>("filter");
    FilterDialog *filterDialog = button->findChild<FilterDialog *>("setFilter");
    emit filterDialog->signalRepeatedApplyFilters();
    tabWidget->setEnabled(true);
    tableView->setEnabled(true);
}

void MainWindow::slotApplyFilters(const QMap<int, QPair<QString, StringMatchType>> &textFilters,
                                  const QMap<int, QPair<int, int>> &numberFilters)
{

    int index = tabWidget->currentIndex();
    Table stateTable = indexTabs[index];
    emit signalUpdateFilter(stateTable, textFilters, numberFilters);

    QLineEdit* searchBar = tabWidget->currentWidget()->findChild<QLineEdit*>("searchBar");
    QString textForSearch = searchBar->text();

    emit signalSearchTerm(textForSearch);

    QSpinBox* searchSpinBox = tabWidget->currentWidget()->findChild<QSpinBox*>("searchSpinBox");

    searchSpinBox->blockSignals(true);
    searchSpinBox->setValue(1); // Задаем диапазон
    searchSpinBox->blockSignals(false);

}
