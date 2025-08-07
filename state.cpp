#include <State.h>


QHash <QObject*, ActionState> State::mapToolBarButtonState = {};

QHash <QObject*, Table> State::mapTableButtonState = {};

QHash <Table,Activation> State::mapTableActivation = {};

QHash<Table, QList<ColumnInfo>> State::mapTableProperties = {};

void State::initializeProperties()
{

    QList<ColumnInfo> tableCitiesColumns =
        {
        {"ID", false, 0 , 29880},
        {"Код области", false, 0 ,0},  // Текстовый столбец
        {"Название области", false, 0 ,0},
        {"Город", false, 0 ,0},
        {"Округ", false, 0 ,0},
        {"Широта", true, -90 , 90},// Числовой столбец
        {"Долгота", true, -180 ,180}
    };

    QList<ColumnInfo> tableWeatherColumns =
        {
        {"Дата", true, 0 ,0}, // Столбец для температуры
        {"Сводка", false, 0 ,0},   // Столбец для погодных условий
        {"Тип осадка", false, 0 ,0},
        {"Температура", true, -50 ,50},
        {"Влажность", true, 0 ,1},
        {"Скорость ветра", true, 0 ,50},
        {"Видимость", true, 0 ,50},
        {"Давление", true, 0 ,1050}
    };

    mapTableProperties[TableCities] = tableCitiesColumns;
    mapTableProperties[TableWeather] = tableWeatherColumns;

}
