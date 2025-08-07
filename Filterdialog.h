#ifndef FILTERDIALOG_H
#define FILTERDIALOG_H

#include <QDialog>
#include <QMap>
#include <QLineEdit>
#include <QSpinBox>
#include <QVBoxLayout>
#include <QComboBox>
#include "columninfo.h"
#include "State.h"



class FilterDialog : public QDialog
{
    Q_OBJECT

public:
    explicit FilterDialog(const QList<ColumnInfo> &tableColumns, QWidget *parent = nullptr);


signals:
    void signalApplyFilters(const QMap<int, QPair<QString, StringMatchType>> &textFilters,
                            const QMap<int, QPair<int, int>> &numberFilters);
    void signalRepeatedApplyFilters();

private slots:
    void emitApplyFilters();


public slots:
    void slotOpenFilterDialog();

private:
    QVBoxLayout *mainLayout;
    QMap<int, QLineEdit *> textFilterFields;
    QMap<int, QComboBox *> textMatchSelectors;
    QMap<int, QPair<QSpinBox *, QSpinBox *>> numberFilterFields; // Поля для числовых фильтров
};



#endif // FILTERDIALOG_H
