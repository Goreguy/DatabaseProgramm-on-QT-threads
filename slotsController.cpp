#include <programcontroller.h>
#include <State.h>

void  ProgramController::slotToolBarActionButton(ActionState state)
{

    (this->*mapToolBarActionButton[state])();

}

void ProgramController::slotTableActionButton(Table state)
{
    if(State::mapTableActivation[state])
    {
        selectTable(state);
        State::mapTableActivation[state] = Activated;
    }

}

void ProgramController::slotSpinBoxValue(int page)
{
    setCurrentPageForDB(page);
    setCurrentPageForWindow();
}

void ProgramController::slotTabActivated(Table state)
{
    updateTableModel(state);
}

void ProgramController::slotSearchTerm(const QString& searchTerm)
{
    search(searchTerm);
}

void ProgramController::slotRelightFoundRow(int index)
{
    setCurrentFoundRowForWindow(index);
}

void ProgramController::slotUpdateFilter(Table state, const QMap<int, QPair<QString, StringMatchType>> &textFilters,
                                               const QMap<int, QPair<int, int>> &numberFilters)
{

    setFilterForDB(state, textFilters,numberFilters);

}
