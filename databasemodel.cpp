#include <databasemodel.h>
#include <QSqlError>

DatabaseModel::DatabaseModel()
{

    mapStateTable[TableCities] = "us_cities";
    mapStateTable[TableWeather] = "weather";

    mapTableState["us_cities"] = TableCities;
    mapTableState["weather"] = TableWeather;

    currentModel = new QStandardItemModel();
    sharedModelForPrevPage = QSharedPointer<QStandardItemModel>(new QStandardItemModel);
    loadingPrevPage = new PageLoader(sharedModelForPrevPage, "prevPageConnection");

    sharedModelForNextPage = QSharedPointer<QStandardItemModel>(new QStandardItemModel);
    loadingNextPage = new PageLoader(sharedModelForNextPage, "nextPageConnection");

    loadingPrevPage->moveToThread(threadLoadPrevPage);
    loadingNextPage->moveToThread(threadLoadNextPage);

    // connect(threadLoadPrevPage, &QThread::started, loadingPrevPage, &PageLoader::PageLoad);
    // connect(threadLoadNextPage, &QThread::started, loadingNextPage, &PageLoader::PageLoad);
    QObject::connect(threadLoadPrevPage, &QThread::started, [this]() {
        loadingPrevPage->slotPageLoad(0);  // начальная загрузка
    });

    QObject::connect(threadLoadNextPage, &QThread::started, [this]() {
        loadingNextPage->slotPageLoad(0);  // начальная загрузка
    });

    connect(this, &DatabaseModel::signalPrevPageLoad, loadingPrevPage, &PageLoader::slotPageLoad);
    connect(this, &DatabaseModel::signalNextPageLoad, loadingNextPage, &PageLoader::slotPageLoad);
    connect(this, &DatabaseModel::signalClearModelInPrev, loadingPrevPage, &PageLoader::slotClearModel);
    connect(this, &DatabaseModel::signalClearModelInNext, loadingNextPage, &PageLoader::slotClearModel);

}

int DatabaseModel::connectDataBase()
{

    db = QSqlDatabase::addDatabase("QPSQL", "main_connection");
    db.setHostName("localhost");
    db.setPort(5432);
    db.setDatabaseName("postgres");
    db.setUserName("postgres");
    db.setPassword("kombat3");

    if(!db.open())
    {
        emit signalShowStatusBarmes("Ошибка подключения!");
        //qDebug() << "Ошибка подключения:" << db.lastError().text();
        return -1;
    }
    emit signalShowStatusBarmes("Подключение успешно");
    model = new QSqlQueryModel();

    return 1;
}

void DatabaseModel::updateModel(QSqlQueryModel *model)
{
    QString query;

    if(currentPage-1 == 0)
    {
        query = mainGeneralQuery + QString(" LIMIT %1 OFFSET %2")
                                       .arg(itemsPerPage)
                                       .arg((currentPage-1) * itemsPerPage);

    }

    threadLoadPrevPage->start();
    threadLoadNextPage->start();



}

 void DatabaseModel::buttonPrev()
{

    if(currentPage > 1)
    {
        copyModelData(currentModel, sharedModelForPrevPage.data());
        currentPage--;
    }

    if(currentPage == 0)
    {
        emit signalNextPageLoad(currentPage+1);
        currentPage++;
        return;
    }
    clearModelsInThreads();
    emit signalPrevPageLoad(currentPage-2);
    emit signalNextPageLoad(currentPage);


}

void DatabaseModel::buttonNext()
{

    if(currentPage < totalPages)
    {
        copyModelData(currentModel, sharedModelForNextPage.data());
        currentPage++;
    }

    if(currentPage == totalPages)
    {
        emit signalPrevPageLoad(currentPage);
        return;
    }
    clearModelsInThreads();
    emit signalPrevPageLoad(currentPage-2);
    emit signalNextPageLoad(currentPage);


}

void DatabaseModel::countTotalPages(const QString& tableName)
{
    QSqlQuery query(db);
    QString queryStr = QString("SELECT COUNT(*) FROM %1").arg(tableName);

    query.exec(queryStr);

    if (query.next())
    {
        totalRecords = query.value(0).toInt();
    }
    totalPages = ((totalRecords + itemsPerPage - 1) / itemsPerPage);

}

int DatabaseModel::getCurrentPage() const
{
    return currentPage;
}

int DatabaseModel::getTotalPages() const
{
    return totalPages;
}

QStringList DatabaseModel::getTotalColumns() const
{
    return columns;
}

QString DatabaseModel::getTableName() const
{
    return tableName;
}

int DatabaseModel::getItemsPerPage() const
{
    return itemsPerPage;
}

void DatabaseModel::setCurrentPage(int page)
{

    //if (currentPage == page) return;
    currentPage = page;
    reloadNewPage(currentPage);

}

void DatabaseModel::updateSelectedTable(Table state)
{
    emit signalShowStatusBarmes("Загрузка...");
    //filterOnOff(false);
    QString& tabName = mapStateTable[state];
    if(tableName == tabName) return;
    tableName = tabName;
    if(state == NonTable)
    {
        currentModel->clear();
        return;
    }
    countTotalPages(tableName);

    QMetaObject::invokeMethod(loadingPrevPage, "setTable",
                              Qt::QueuedConnection,
                              Q_ARG(QString, tableName));
    QMetaObject::invokeMethod(loadingNextPage, "setTable",
                              Qt::QueuedConnection,
                              Q_ARG(QString, tableName));
    updateModel(model);

    if(State::mapTableActivation[state] == NotActivated)
    {
        QEventLoop loop3;
        connect(loadingNextPage, &PageLoader::signalTheOnlyPageLoaded, &loop3, &QEventLoop::quit, Qt::SingleShotConnection);
    // connect(loadingNextPage, &PageLoader::signalTheOnlyPageLoaded, &loop3, &QEventLoop::quit);
        emit signalNextPageLoad(currentPage-1);
        loop3.exec();
        copyModelData(currentModel, sharedModelForNextPage.data());

        loadPagesWithConditions(currentPage);
    }

}

QStringList DatabaseModel::countTotalColumns(const QString& tableName)
{
    QSqlQuery columnQuery(QString("SELECT * FROM %1 LIMIT 0").arg(tableName),db);
    QStringList column;

    // Получаем имена всех столбцов
    for (int i = 0; i < columnQuery.record().count(); ++i)
    {
        if (columnQuery.record().fieldName(i).contains(' '))
        {
            column << QString("\"%1\"").arg(columnQuery.record().fieldName(i));
            continue;

        }
        column << columnQuery.record().fieldName(i);
    }

    return column;
}

QVector<int> DatabaseModel::searchProcess(const QString& searchTerm)
{

    // финальный SQL-запрос
    ///////////////////////////////////////////////////////////////////////////////////////////////////
    QVector<int> foundRowIndexes;

    model->setQuery(mainGeneralQuery,db);

    while (model->canFetchMore())
    {
        model->fetchMore();
    }

    for (int row = 0; row < model->rowCount(); ++row)
    {
        for (int col = 0; col < columns.size()+1; ++col)
        {
            QString value = model->index(row, col).data().toString();
            if (value.contains(searchTerm, Qt::CaseInsensitive))
            {
                foundRowIndexes.append(row+1);  // Сохраняем индекс строки
                break;
            }
        }
    }
    return foundRowIndexes;

}

QVector<int> DatabaseModel::searchTerm(const QString& searchTerm)
{
    QVector<int> foundRowIndexes = searchProcess(searchTerm);


    reloadNewPage(currentPage);
    return foundRowIndexes;
}

QVector<int> DatabaseModel::setFilter(Table state, const QMap<int, QPair<QString, StringMatchType>> &textFilters,
                                       const QMap<int, QPair<int, int>> &numberFilters)
{
    //emit signalShowStatusBarmes("Загрузка...");
    QString tableName = mapStateTable[state];
    columns = countTotalColumns(tableName);

    mainGeneralQuery = QString("SELECT %1 FROM %2 WHERE 1=1").arg(columns.join(", "),tableName);

    for (auto it = textFilters.begin(); it != textFilters.end(); ++it)
    {
        int columnIndex = it.key();
        QString filterValue = it.value().first;
        StringMatchType matchType = it.value().second;

        if (filterValue.isEmpty()) continue;

        switch (matchType)
        {
        case ExactMatch:
            mainGeneralQuery += QString(" AND %1 = '%2'").arg(columns[columnIndex], filterValue);
            break;
        case StartsWith:
            mainGeneralQuery += QString(" AND %1 LIKE '%2%'").arg(columns[columnIndex], filterValue);
            break;
        case EndsWith:
            mainGeneralQuery += QString(" AND %1 LIKE '%%2'").arg(columns[columnIndex], filterValue);
            break;
        }
    }

    for (auto it = numberFilters.begin(); it != numberFilters.end(); ++it)
    {
        int columnIndex = it.key();
        int minValue = it.value().first;
        int maxValue = it.value().second;
        if (minValue == 0 && maxValue == 0) continue;

        mainGeneralQuery += QString(" AND %1 BETWEEN %2 AND %3").arg(columns[columnIndex]).arg(minValue).arg(maxValue);
    }
    QVector<int> foundRowIndexes{};
    QSqlQuery query(mainGeneralQuery,db);
    int rowIndex = 1;

    while (query.next())
    {
        foundRowIndexes.append(rowIndex);
        rowIndex++;
    }


    totalPages = ((rowIndex - 1) + itemsPerPage - 1) / itemsPerPage;

    filterOnOff(true);

    return foundRowIndexes;

}

QStandardItemModel* DatabaseModel::copySqlQueryModel(QSqlQueryModel* sourceModel)
{
    QStandardItemModel* newModel = new QStandardItemModel();

    int rows = sourceModel->rowCount();
    int columns = sourceModel->columnCount();

    for (int col = 0; col < columns; ++col) {
        QString header = sourceModel->headerData(col, Qt::Horizontal).toString();
        newModel->setHorizontalHeaderItem(col, new QStandardItem(header));
    }

    for (int row = 0; row < rows; ++row) {
        for (int col = 0; col < columns; ++col) {
            QVariant data = sourceModel->data(sourceModel->index(row, col));
            newModel->setItem(row, col, new QStandardItem(data.toString()));
        }
    }

    return newModel;
}

void DatabaseModel::copyModelData(QStandardItemModel* dest, const QStandardItemModel* src)
{
    dest->clear();

    dest->setColumnCount(src->columnCount());
    dest->setRowCount(src->rowCount());

    // Копируем заголовки
    for (int col = 0; col < src->columnCount(); ++col) {
        dest->setHeaderData(col, Qt::Horizontal, src->headerData(col, Qt::Horizontal));
    }

    // Копируем элементы
    for (int row = 0; row < src->rowCount(); ++row)
    {
        for (int col = 0; col < src->columnCount(); ++col)
        {
            QVariant data = src->data(src->index(row, col));
            QStandardItem* item = new QStandardItem;
            item->setData(data, Qt::DisplayRole);
            dest->setItem(row, col, item);
        }
    }
}

QVector<int> DatabaseModel::countRows(Table state )
{
    QString tableName = mapStateTable[state];

    QString queryStr = QString("SELECT * FROM %1").arg(tableName);
    QSqlQuery query(db);

    QVector<int> foundRowIndexes{};
    int rowIndex = 1;

    if (!query.exec(queryStr))
    {
        qDebug() << "Ошибка запроса:" << query.lastError().text();
    }

    while (query.next())
    {
        foundRowIndexes.append(rowIndex);
        rowIndex++;
    }

    return foundRowIndexes;
}


void DatabaseModel::reloadNewPage(int p)
{
    clearModelsInThreads();

    QEventLoop loop3;
    connect(loadingNextPage, &PageLoader::signalTheOnlyPageLoaded, &loop3, &QEventLoop::quit, Qt::SingleShotConnection);////////////////////////////////
    emit signalNextPageLoad(p-1);
    loop3.exec();

    copyModelData(currentModel, sharedModelForNextPage.data());

    loadPagesWithConditions(p);

}

void DatabaseModel::loadPagesWithConditions(int page)
{

    if((page-1) == 0)
    {
        emit signalNextPageLoad((page-1)+1);
        return;
    }
    if(page == totalPages)
    {
        emit signalPrevPageLoad((page-1)-1);
        return;
    }
    emit signalNextPageLoad((page-1)+1);
    emit signalPrevPageLoad((page-1)-1);
}

void DatabaseModel::clearModelsInThreads()
{
    QEventLoop loop1;
    connect(loadingPrevPage, &PageLoader::signalClearingFinished, &loop1, &QEventLoop::quit, Qt::SingleShotConnection);
    emit signalClearModelInPrev();
    loop1.exec();

    QEventLoop loop2;
    connect(loadingNextPage, &PageLoader::signalClearingFinished, &loop2, &QEventLoop::quit, Qt::SingleShotConnection);
    emit signalClearModelInNext();
    loop2.exec();
}

void DatabaseModel::filterOnOff(bool a)
{
    QMetaObject::invokeMethod(loadingPrevPage, "setQueryInThreads", Qt::QueuedConnection,
                              Q_ARG(QString, mainGeneralQuery),
                              Q_ARG(bool, a));

    QMetaObject::invokeMethod(loadingNextPage, "setQueryInThreads", Qt::QueuedConnection,
                              Q_ARG(QString, mainGeneralQuery),
                              Q_ARG(bool, a));
}

