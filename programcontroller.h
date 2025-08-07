#ifndef PROGRAMCONTROLLER_H
#define PROGRAMCONTROLLER_H

#include <databasemodel.h>
#include <mainwindow.h>
#include <State.h>

class ProgramController: public QObject
{
    Q_OBJECT

private:
    DatabaseModel* dbModel;
    MainWindow* mainWind;
    QVector <int> vector_light_row;

public:
    typedef void (ProgramController::*StateFunction)();
    static QHash  <ActionState, StateFunction> mapToolBarActionButton;

    explicit ProgramController(DatabaseModel *a, MainWindow *b) ;

    void prevButton();
    void nextButton();

    void selectTable(Table state);

    void updateTableModel(Table state);

    int currentPageFromModel() const;
    int totalPagesFromModel() const;

    void setCurrentPageForWindow();
    void setCurrentFoundRowForWindow(int index);
    void setTotalPagesForWindow();
    void setCurrentPageForDB(int page);
    void search(const QString& searchTerm);
    void setFilterForDB(Table state, const QMap<int, QPair<QString, StringMatchType>> &textFilters,
                                 const QMap<int, QPair<int, int>> &numberFilters);


private:
    void connectTableWithModel();


public slots:
    void slotToolBarActionButton(ActionState state);
    void slotTableActionButton(Table state);
    void slotSpinBoxValue(int page);
    void slotTabActivated(Table state);
    void slotRelightFoundRow(int index);
    void slotSearchTerm(const QString& searchTerm);
    void slotUpdateFilter(Table state, const QMap<int, QPair<QString, StringMatchType>> &textFilters,
                                const QMap<int, QPair<int, int>> &numberFilters);


};

#endif // PROGRAMCONTROLLER_H
