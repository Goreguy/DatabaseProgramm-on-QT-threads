#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTableView>
#include <QSqlTableModel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QWidget>
#include <QSpinBox>
#include <QLabel>
#include <QLineEdit>
#include <QToolBar>
#include <QHeaderView>
#include <State.h>
#include <QListWidget>
#include <QCheckBox>
#include <QToolButton>
#include <QWidgetAction>
#include "Filterdialog.h"
#include <QStandardItemModel>


class ProgramController;


QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

private:

    QGridLayout *layout;
    Ui::MainWindow *ui;

    QTableView *tableView;

    QHBoxLayout *hboxLayout;
    QTabWidget* tabWidget;
    std::vector <Table> indexTabs;

    QMap <Table, QString> mapStateTable;
    QList<QCheckBox*> filterColumns;
    QList<int> selectedFilterColumns;

public:


    MainWindow(QWidget *parent = nullptr);

    void showModel(QStandardItemModel* model) ;
    void setCurrentPage(int page);
    void setTotalPages(int page);
    void setTotalFoundRows(int number);
    void highlightRow(int row);

    ~MainWindow();

private:
    QGridLayout* createLayout();



    void createPrevNextButton(QToolBar* toolB);
    void createSpinBoxWidget(QToolBar* toolB);
    void showMessageStatusBar(const QString & text);
    void updateSelectedColumns();

    QTableView* createTableView(QGridLayout* mainLayout);

    void createFilter(QToolBar* toolB, Table& stateTablename);

    void createTabWidget(QGridLayout* mainLayout);
    void createSearchBar(QToolBar* toolB);
    void createMenuBar();
    void createMenuAndToolBar(QGridLayout* mainLayout);
    void createNewTab(QTabWidget* tab_widget, Table state);

    QAction * createAction(const QString &actionName);
    void connectAction(QAction* action,const ActionState state);
    void connectTableAction(QAction* action,const Table state);
    QMenu * createMenu(const QString &menuName);

    int getCurrentPage ();

public slots:
    void slotShowStatusBar(const QString & text);
    void slotToolBarActionClicked();
    void slotTableActionClicked();
    void slotMainSpinBoxValueChange();
    void slotTabActiv(int index);
    void slotCloseTab(int index);
    void slotSearch();
    void slotSearchValueChanged(int index);
    void slotApplyFilters(const QMap<int, QPair<QString, StringMatchType>> &textFilters,
                          const QMap<int, QPair<int, int>> &numberFilters);



signals:
    void signalRelightFoundRow(int index);
    void signalToolBarActionButton(ActionState state);
    void signalTableActionButton(Table state);
    void signalSpinBoxValue(int page);
    void signalTabActivated(Table state);
    void signalSearchTerm(const QString& searchTerm);
    void signalUpdateFilter(Table state, const QMap<int, QPair<QString, StringMatchType>> &textFilters,
                                  const QMap<int, QPair<int, int>> &numberFilters);


};
#endif // MAINWINDOW_H
