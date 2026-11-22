#include "mainwindow.h"
#include "container.h"
#include "./ui_mainwindow.h"
#include <QAction>
#include <QActionGroup>
#include <QColorDialog>
#include <QMenu>
#include <QMenuBar>
#include <QStatusBar>
#include <QToolBar>
#include <QFileDialog>
#include <QMessageBox>
#include <QKeySequence>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    setWindowTitle("Laba 7");
    storage = new Container();
    widget = new PaintBox(storage, this);
    setCentralWidget(widget);

    createActions();
    createToolBar();
    createMenu();
}

QAction* MainWindow::makeAction(const QString& text, Tool tool){
    QAction* action = new QAction(text, this);
    action->setCheckable(true);
    tool_group->addAction(action);
    connect(action, &QAction::triggered, this, [this, tool]{
        widget->setTool(tool);
        widget->setFocus();
    });
    return action;
}

void MainWindow::createActions(){
    tool_group = new QActionGroup(this);
    tool_group->setExclusive(true);
    action_choose = makeAction("Выбор объектов", Tool::Choose);
    action_rectangle = makeAction("Прямоугольник", Tool::Rectangle);
    action_square = makeAction("Квадрат", Tool::Square);
    action_ellipse = makeAction("Эллипс", Tool::Ellipse);
    action_circle = makeAction("Круг", Tool::Circle);
    action_line = makeAction("Отрезок", Tool::Line);
    action_choose->setChecked(true);

    action_setColor = new QAction("Цвет", this);
    connect(action_setColor, &QAction::triggered, this, &MainWindow::chooseColor);

    action_delete = new QAction("Удалить выделенные объекты", this);
    action_delete->setShortcut(Qt::Key_Delete);
    connect(action_delete, &QAction::triggered, this, &MainWindow::deleteSelected);

    action_select_all = new QAction("Выделить все объекты", this);
    action_select_all->setShortcut(QKeySequence::SelectAll);
    connect(action_select_all, &QAction::triggered, this, &MainWindow::selectAllObjects);

    action_make_group = new QAction("Новая группа", this);
    action_make_group->setShortcut(QKeySequence(Qt::CTRL | Qt::Key_G));
    connect(action_make_group, &QAction::triggered, this, &MainWindow::makeNewGroup);

    action_delete_groups = new QAction("Удалить выделенные группы", this);
    action_delete_groups->setShortcut(QKeySequence(Qt::CTRL | Qt::SHIFT | Qt::Key_G));
    connect(action_delete_groups, &QAction::triggered, this, &MainWindow::deleteGroups);

    action_save = new QAction("Сохранить проект", this);
    action_save->setShortcut(QKeySequence::Save);
    connect(action_save, &QAction::triggered, this, &MainWindow::saveProject);

    action_load = new QAction("Загрузить проект", this);
    action_load->setShortcut(QKeySequence::Open);
    connect(action_load, &QAction::triggered, this, &MainWindow::loadProject);

    action_quit = new QAction("Выход", this);
    action_quit->setShortcut(QKeySequence::Quit);
    connect(action_quit, &QAction::triggered, this, &QWidget::close);
}

void MainWindow::createToolBar(){
    QToolBar* tool_bar = addToolBar("Функции");
    tool_bar->setMovable(false);

    tool_bar->addAction(action_choose);
    tool_bar->addAction(action_rectangle);
    tool_bar->addAction(action_square);
    tool_bar->addAction(action_ellipse);
    tool_bar->addAction(action_circle);
    tool_bar->addAction(action_line);

    tool_bar->addAction(action_setColor);
    tool_bar->addAction(action_delete);
    tool_bar->addAction(action_select_all);

    tool_bar->addAction(action_make_group);
    tool_bar->addAction(action_delete_groups);
}

void MainWindow::createMenu(){
    QMenu* menu_objects = menuBar()->addMenu("Объекты");

    menu_objects->addAction(action_rectangle);
    menu_objects->addAction(action_square);
    menu_objects->addAction(action_ellipse);
    menu_objects->addAction(action_circle);
    menu_objects->addAction(action_line);
    menu_objects->addAction(action_make_group);
    menu_objects->addAction(action_delete_groups);

    QMenu* menu_edit = menuBar()->addMenu("Редактирование");

    menu_edit->addAction(action_setColor);
    menu_edit->addAction(action_delete);
    menu_edit->addAction(action_select_all);

    QMenu* menu_app = menuBar()->addMenu("Приложение");

    menu_app->addAction(action_save);
    menu_app->addAction(action_load);
    menu_app->addAction(action_quit);
}

void MainWindow::chooseColor(){
    QColor color = QColorDialog::getColor(storage->getDefaultColor(), this, "Цвет");
    if (!color.isValid()){
        return;
    }
    storage->setDefaultColor(color);
    storage->setSelectColor(color);
    widget->update();
}

void MainWindow::deleteSelected(){
    storage->deleteObjects();
    widget->update();
}

void MainWindow::selectAllObjects(){
    storage->selectAllElements();
    widget->update();
}

void MainWindow::makeNewGroup(){
    if (!storage->makeGroup()){
        statusBar()->showMessage("Выделите не менее 2 объектов", 3000);
    }
    widget->update();
}

void MainWindow::deleteGroups(){
    if (!storage->deleteSelectedGroups()){
        statusBar()->showMessage("Выделите группу для разгруппировки", 3000);
    }
    widget->update();
}

void MainWindow::saveProject(){
    const QString file_name = QFileDialog::getSaveFileName(this, "Сохранить проект", QString(), "Текстовый файл (*.txt)");
    if (file_name.isEmpty()){
        return;
    }
    if (!storage->saveContainter(file_name)){
        statusBar()->showMessage("Файл не сохранён", 3000);
    } else {
        statusBar()->showMessage("Файл сохранён: " + file_name, 3000);
    }
}

void MainWindow::loadProject(){
    const QString file_name = QFileDialog::getOpenFileName(this, "Загрузить проект", QString(), "Текстовый файл (*.txt)");
    if (file_name.isEmpty()){
        return;
    }
    if (!storage->loadContainer(file_name, factory)){
        statusBar()->showMessage("Файл не загружен", 3000);
    } else {
        widget->update();
        statusBar()->showMessage("Файл загружен: " + file_name, 3000);
    }
}

MainWindow::~MainWindow()
{
    delete storage;
    delete ui;
}
