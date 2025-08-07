#ifndef COLUMNINFO_H
#define COLUMNINFO_H

#include <QString>

struct ColumnInfo
{
    QString name;    // Название столбца
    bool isNumeric;
    int minRange;
    int maxRange;    // Является ли столбец числовым
};

enum StringMatchType
{
    ExactMatch,  // Полное совпадение
    StartsWith,  // Совпадение начала строки
    EndsWith     // Совпадение конца строки
};

#endif // COLUMNINFO_H

