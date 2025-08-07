#ifndef STATES_H
#define STATES_H
#include <QHash>
#include <QList>
#include "Filterdialog.h"


enum ActionState
{
    SelectTable,
    NextPage,
    PreviousPage,
    NextFoundRow,
    PreviousFoundRow,
    Filter,

    Default
};

enum Table
{
    TableCities,
    TableWeather,

    NonTable
};

enum Activation
{
    Activation_Default,
    Activated,
    NotActivated

};

class State
{
public:
    static QHash<QObject*, ActionState> mapToolBarButtonState;
    static QHash<QObject*, Table> mapTableButtonState;
    static QHash<Table,Activation > mapTableActivation;
    static QHash<Table, QList<ColumnInfo>> mapTableProperties;
    static void initializeProperties();



};
#endif // STATES_H
