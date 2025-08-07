#ifndef DATABASEMODEL_H
#define DATABASEMODEL_H

#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlTableModel>
#include <QVector>
#include <QSqlRecord>
#include <State.h>
#include "columninfo.h"
#include "pageloader.h"
#include <QThread>
#include <QStandardItemModel>
#include <QSharedPointer>
#include <QEventLoop>

class DatabaseModel: public QObject
{
    Q_OBJECT

private:

    QSqlDatabase db;
    QSharedPointer<QStandardItemModel> sharedModelForPrevPage;
    QSharedPointer<QStandardItemModel> sharedModelForNextPage;
    QStandardItemModel* currentModel;
    QSqlQueryModel *model;
    QString tableName{""};
    int totalRecords{0};
    int totalPages{0};
    int currentPage{1};
    const int itemsPerPage {15};
    QStringList columns;
    QString mainGeneralQuery {""};
    void filterOnOff(bool a);
//все для потоков



    PageLoader* loadingPrevPage;
    PageLoader* loadingNextPage;
    QThread* threadLoadPrevPage = new QThread;
    QThread* threadLoadNextPage = new QThread;

    QMap <Table, QString> mapStateTable;
    QMap <QString, Table> mapTableState;
    QVector<QVariantList> rows;

public:

    DatabaseModel();

    QStandardItemModel* getModel() const
    {
        return currentModel;
    }

    int connectDataBase();

    void buttonPrev();
    void buttonNext();

    int getCurrentPage() const;
    int getTotalPages() const;
    QStringList getTotalColumns() const;
    QString getTableName() const;
    int getItemsPerPage() const;


    QVector<int> setFilter(Table state, const QMap<int, QPair<QString, StringMatchType>> &textFilters,
                            const QMap<int, QPair<int, int>> &numberFilters);
    void setCurrentPage(int page);
    void updateSelectedTable(Table state);
    QVector<int> searchTerm(const QString& searchTerm);
    QVector<int> countRows(Table state);

private:

    void updateModel(QSqlQueryModel *model);
    void countTotalPages(const QString& tabName);
    QVector<int> searchProcess(const QString& searchTerm);
    QStringList countTotalColumns(const QString& tableName);
    QStandardItemModel* copySqlQueryModel(QSqlQueryModel* sourceModel);
    void copyModelData(QStandardItemModel* dest, const QStandardItemModel* src);
    void reloadNewPage(int p);
    void loadPagesWithConditions(int page);
    void clearModelsInThreads();


signals:
    void signalShowStatusBarmes(const QString & text);
    void signalNextPageLoad(int p);
    void signalPrevPageLoad(int p);
    void signalClearModelInPrev();
    void signalClearModelInNext();


};

#endif // DATABASEMODEL_H
