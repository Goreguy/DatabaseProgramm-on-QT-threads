#include "Filterdialog.h"
#include <QLabel>
#include <QFormLayout>
#include <QPushButton>
#include <QPair>



FilterDialog::FilterDialog(const QList<ColumnInfo> &tableColumns, QWidget *parent)
    : QDialog(parent), mainLayout(new QVBoxLayout(this)) {

    for (int i = 0; i < tableColumns.size(); ++i)
    {
        const ColumnInfo &column = tableColumns[i];
        QFormLayout *formLayout = new QFormLayout;
        formLayout->addRow(new QLabel(QString("Фильтр для столбца: %1").arg(column.name)));

        if (column.isNumeric)
        {
            // Поля для числового диапазона
            QSpinBox *minValue = new QSpinBox(this);
            QSpinBox *maxValue = new QSpinBox(this);
            minValue->setRange(column.minRange, column.maxRange); // Пример диапазона
            maxValue->setRange(column.minRange, column.maxRange);

            formLayout->addRow("Минимум:", minValue);
            formLayout->addRow("Максимум:", maxValue);
            numberFilterFields[i] = qMakePair(minValue, maxValue);
        }
        else
        {
            // Поле для текстового фильтра
            QLineEdit *textFilter = new QLineEdit(this);
            QComboBox *matchTypeSelector = new QComboBox(this);

            matchTypeSelector->addItem("Полностью совпадает", ExactMatch);
            matchTypeSelector->addItem("Совпадает только начало", StartsWith);
            matchTypeSelector->addItem("Совпадает только конец", EndsWith);

            formLayout->addRow(textFilter);
            formLayout->addRow("Тип сравнения:", matchTypeSelector);
            textFilterFields[i] = textFilter;
            textMatchSelectors[i] = matchTypeSelector;
        }

        mainLayout->addLayout(formLayout);
    }

    QPushButton *applyButton = new QPushButton("Применить", this);
    connect(applyButton, &QPushButton::clicked, this, &FilterDialog::emitApplyFilters);
    connect(this, &FilterDialog::signalRepeatedApplyFilters, this, &FilterDialog::emitApplyFilters);

    mainLayout->addWidget(applyButton);
    setLayout(mainLayout);
}

void FilterDialog::emitApplyFilters()
{
    QMap<int, QPair<QString, StringMatchType>> textFilters;
    QMap<int, QPair<int, int>> numberFilters;

    for (auto it = textFilterFields.begin(); it != textFilterFields.end(); ++it)
    {
        int columnIndex = it.key();
        QString textValue = it.value()->text();
        StringMatchType matchType = static_cast<StringMatchType>(textMatchSelectors[columnIndex]->currentData().toInt());

        textFilters[columnIndex] = QPair<QString, StringMatchType>(textValue, matchType);
    }

    for (auto it = numberFilterFields.begin(); it != numberFilterFields.end(); ++it)
    {
        int columnIndex = it.key();
        int minValue = it.value().first->value();
        int maxValue = it.value().second->value();

        numberFilters[columnIndex] =QPair<int, int>(minValue, maxValue);
    }

    emit signalApplyFilters(textFilters, numberFilters);
    accept();
}

void FilterDialog::slotOpenFilterDialog()
{
    exec(); // Открытие диалога фильтра
}
