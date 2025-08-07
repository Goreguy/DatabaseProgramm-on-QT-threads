#include "pageloader.h"


PageLoader::PageLoader(QSharedPointer<QStandardItemModel> sharedModel, const QString& connectionName, QObject* parent)
    : copiedModel(sharedModel), connName(connectionName), QObject(parent)
{
    mainQuery = "SELECT * FROM %1 LIMIT %2 OFFSET %3";

}

void PageLoader::slotPageLoad(int p)
{
    QMutexLocker locker(&modelMutex);
    page = p;
    model->setQuery(QSqlQuery());

    connectToDataBase();

    createQuery();

    CopyInModel();

    emit signalTheOnlyPageLoaded();

}


void PageLoader::connectToDataBase()
{
    if (QSqlDatabase::contains(connName)) return;

    database = QSqlDatabase::addDatabase("QPSQL", connName);
    database.setHostName("localhost");
    database.setPort(5432);
    database.setDatabaseName("postgres");
    database.setUserName("postgres");
    database.setPassword("kombat3");

    if(!database.open())
    {
        //emit signalShowStatusBarmes("Ошибка подключения!");
        qDebug() << "Ошибка подключения:";
    }
    qDebug() << "Подключение в потоке успешно:";
    // emit signalShowStatusBarmes("Подключение успешно");
}

void PageLoader::createQuery()
{

    if(filter)
    {
        QString query = mainQuery + QString(" LIMIT %1 OFFSET %2")
                                        .arg(itemsPerPage)
                                        .arg((page) * itemsPerPage);
        model->setQuery(query,database);
        return;
    }
    QString query = mainQuery
                        .arg(tableName)
                        .arg(itemsPerPage)
                        .arg((page) * itemsPerPage);
    model->setQuery(query,database);


}

void PageLoader::CopyInModel()
{
    int rows = model->rowCount();
    int columns = model->columnCount();

    for (int col = 0; col < columns; ++col)
    {
        QString header = model->headerData(col, Qt::Horizontal).toString();
        copiedModel->setHorizontalHeaderItem(col, new QStandardItem(header));
    }

    for (int row = 0; row < rows; ++row)
    {
        for (int col = 0; col < columns; ++col)
        {
            QVariant data = model->data(model->index(row, col));
            copiedModel->setItem(row, col, new QStandardItem(data.toString()));
        }
    }
}

void PageLoader::setTable(const QString& tabName)
{
    filter = false;
    mainQuery = "SELECT * FROM %1 LIMIT %2 OFFSET %3";
    tableName = tabName;
    model->setQuery(QSqlQuery());
    copiedModel->clear();
}

void PageLoader::slotClearModel()
{
    model->setQuery(QSqlQuery());
    copiedModel->clear();
    emit signalClearingFinished();

}

void PageLoader::setQueryInThreads(const QString& queryStr, bool filterState)
{
    mainQuery = queryStr;
    filter = filterState;
}

