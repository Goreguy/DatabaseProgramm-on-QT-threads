#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <programcontroller.h>

void MainWindow::createMenuAndToolBar(QGridLayout* mainLayout)
{
    createTabWidget(mainLayout);
    createMenuBar();

}

void MainWindow::createTabWidget(QGridLayout* mainLayout)
{
    tabWidget = new QTabWidget(this);
    tabWidget->setFixedHeight(80);
    tabWidget->setTabsClosable(true);
    mainLayout->addWidget(tabWidget);

    connect(tabWidget, &QTabWidget::currentChanged,this, &MainWindow::slotTabActiv);
    connect(tabWidget, &QTabWidget::tabCloseRequested, this, &MainWindow::slotCloseTab);

}

void MainWindow::createSearchBar(QToolBar* toolB)
{

    Table stateTablename = State::mapTableButtonState[sender()];

    QLabel* searchInfoLabel = new QLabel (toolB);
    searchInfoLabel->setObjectName("searchInfoLabel");
    QSpinBox* searchSpinBox = new QSpinBox (toolB);
    searchSpinBox->setObjectName("searchSpinBox");

    searchSpinBox->setFixedSize(100, 30);
    searchInfoLabel->setFixedSize(50, 30);
    searchSpinBox->setValue(0);

    connect(searchSpinBox, &QSpinBox::valueChanged, this, &MainWindow::slotSearchValueChanged);
    toolB->addWidget(searchSpinBox);
    toolB->addWidget(searchInfoLabel);


    createFilter(toolB, stateTablename);

    QLineEdit *searchBar= new QLineEdit (this);
    searchBar->setObjectName("searchBar");
    searchBar->setPlaceholderText(QString(QChar(0xD83D)) + QChar(0xDD0D));
    searchBar->setFixedSize(200, 30);
    connect(searchBar, &QLineEdit::returnPressed, this, &MainWindow::slotSearch);
    toolB->addWidget(searchBar);
}



void MainWindow::createMenuBar()
{
    QMenu *fileMenu = createMenu("Файл");
    QAction *actionSave = createAction("Сохранить");
    fileMenu->addAction(actionSave);
    fileMenu->setEnabled(false);

    QMenu *settingsMenu = createMenu("Настройки");
    QAction *actionNumberOfRecords = createAction("Количество записей");
    settingsMenu->addAction(actionNumberOfRecords);
    settingsMenu->setEnabled(false);

    QMenu *tableMenu = createMenu("Таблица");
    QAction *actionSelectTableCities = createAction(mapStateTable[TableCities]);
    connectTableAction(actionSelectTableCities, TableCities);

    QAction *actionSelectTableWeather = createAction(mapStateTable[TableWeather]);
    connectTableAction(actionSelectTableWeather, TableWeather);

    tableMenu->addAction(actionSelectTableCities);
    tableMenu->addAction(actionSelectTableWeather);


}

void MainWindow::createPrevNextButton(QToolBar* toolB)
{
    QAction * button = createAction(QString::fromUtf8("\u2190"));
    connectAction(button, PreviousPage);
    button->setParent(toolB);
    toolB->addAction(button);
    button->setShortcut(QKeySequence(Qt::Key_Left));
    createSpinBoxWidget(toolB);

    button = createAction(QString::fromUtf8("\u2192"));
    connectAction(button, NextPage);
    button->setParent(toolB);
    toolB->addAction(button);
    button->setShortcut(QKeySequence(Qt::Key_Right));
}

QAction * MainWindow::createAction(const QString &actionName )
{
    QAction * button = new QAction (this);
    button->setObjectName(actionName);
    button->setText(actionName);

    return button;
}

void MainWindow::connectAction(QAction* action,const ActionState state )
{
    State::mapToolBarButtonState[action]=state;
    connect(action, &QAction::triggered, this, &MainWindow::slotToolBarActionClicked);
}

void MainWindow::connectTableAction(QAction* action,const Table state )
{
    State::mapTableButtonState[action]=state;
    connect(action, &QAction::triggered, this, &MainWindow::slotTableActionClicked);
}

QMenu * MainWindow::createMenu(const QString &menuName)
{
    QMenu *menu = menuBar()->addMenu(menuName);
    return menu;
}

void MainWindow::createSpinBoxWidget(QToolBar* toolB)
{
    QLabel* totalPageLabel = new QLabel (toolB);
    totalPageLabel->setObjectName("totalPageLabel");
    QSpinBox* pageSpinBox = new QSpinBox (toolB);
    pageSpinBox->setObjectName("pageSpinBox");

    pageSpinBox->setFixedSize(50, 30);
    totalPageLabel->setFixedSize(80, 30);
    pageSpinBox->setStyleSheet("QSpinBox::up-button { width: 0; height: 0; border: none; }"
                               "QSpinBox::down-button { width: 0; height: 0; border: none; }");

    pageSpinBox->setValue(1);
    QLineEdit* spinBoxEditor = pageSpinBox->findChild<QLineEdit*>();
    connect(spinBoxEditor, &QLineEdit::returnPressed, this, &MainWindow::slotMainSpinBoxValueChange);
    toolB->addWidget(pageSpinBox);
    toolB->addWidget(totalPageLabel);
}

void MainWindow::createNewTab(QTabWidget* tab_widget, Table state)
{
    tab_widget->blockSignals(true);


    QString& tableName = mapStateTable[state];
    int tabCount = tab_widget->count();
    for (int i = 0; i < tabCount; ++i)
    {
        if (tab_widget->tabText(i) == tableName)
        {
            tab_widget->setCurrentIndex(i);
            tab_widget->blockSignals(false);
            return; // Вкладка с таким именем уже существует
        }
    }

    QWidget *tab = new QWidget(tab_widget);

    QVBoxLayout *lay = new QVBoxLayout(tab);
    QToolBar* toolB = new QToolBar(tab);

    tab->setLayout(lay);
    lay->addWidget(toolB);

    createPrevNextButton(toolB);

    // QWidget *spacerLeft = new QWidget();
    // spacerLeft->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
    // toolB->addWidget(spacerLeft);//спейсер

    QWidget *spacerRight = new QWidget();
    spacerRight->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
    toolB->addWidget(spacerRight);//спейсер

    tabCount = tab_widget->addTab(tab, tableName);
    indexTabs.push_back(state);

    createSearchBar(toolB);


    tab_widget->setCurrentIndex(tabCount);
    tab_widget->blockSignals(false);

}


