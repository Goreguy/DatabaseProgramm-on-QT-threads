#ifndef PAGELOADER_H
#define PAGELOADER_H

#include <QString>
#include <QThread>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlTableModel>
#include <QSqlError>
#include <QStandardItemModel>
#include <QSharedPointer>
#include <QMutex>

class PageLoader : public QObject
{
    Q_OBJECT

private:

    QString tableName;
    QString connName;
    int page;
    int itemsPerPage{15};
    QSqlQueryModel *model = new QSqlQueryModel;
    QSharedPointer<QStandardItemModel> copiedModel;
    QMutex modelMutex;
    QSqlDatabase database;
    QString mainQuery;
    bool filter{false};

public:
    explicit PageLoader(QSharedPointer<QStandardItemModel> sharedModel, const QString& connectionName, QObject* parent = nullptr);


    void connectToDataBase();
    void createQuery();
    void CopyInModel();
    Q_INVOKABLE void setTable(const QString& tabName);
    Q_INVOKABLE void setQueryInThreads(const QString& queryStr, bool filterState);
    //void setPage(int p);


signals:
    // void errorOccurred(QString message);
    // void signalCopyInModel(QSqlQueryModel* sourceModel);
    void signalTheOnlyPageLoaded();
    void signalClearingFinished();

public slots:
    // void slotCopyInModel(QSqlQueryModel* sourceModel);
    void slotPageLoad(int p); // Вызывается из QThread
    void setPage(int p) { page = p; }
    void slotClearModel();



};

#endif // PAGELOADER_H
