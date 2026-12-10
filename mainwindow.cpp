#include "mainwindow.h"
#include "commands/setcolor.h"
#include "commands/copy.h"
#include "commands/cut.h"
#include "commands/paste.h"
#include "commands/history.h"
#include "commands/deleteobjects.h"
#include "commands/makegroup.h"
#include "commands/load.h"
#include "commands/save.h"
#include "commands/select.h"
#include "commands/ungroup.h"
#include "container.h"
#include "figures.h"
#include "paintbox.h"
#include "propertypanel.h"
#include "tree.h"
#include <QApplication>
#include "./ui_mainwindow.h"
#include <QAction>
#include <QActionGroup>
#include <QColorDialog>
#include <QDockWidget>
#include <QListWidget>
#include <QMenu>
#include <QMenuBar>
#include <QStatusBar>
#include <QStyle>
#include <QToolBar>
#include <QFileDialog>
#include <QKeySequence>
#include <utility>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , state(std::make_unique<Container>())
    , factory(std::make_unique<ObjectFactory>())
    , command_history(std::make_unique<History>(*state))
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    setWindowTitle("Laba 7");
    widget = new PaintBox(*state, *factory, *command_history, this);
    setCentralWidget(widget);

    createActions();
    createHistory();
    createStatePanels();
    createToolBar();
    createMenu();
    resize(1440,900);
}

QAction* MainWindow::makeAction(const QString& text, Tools tool){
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
    action_choose = makeAction("Выбор объектов", Tools::Choose);
    action_rectangle = makeAction("Прямоугольник", Tools::Rectangle);
    action_square = makeAction("Квадрат", Tools::Square);
    action_ellipse = makeAction("Эллипс", Tools::Ellipse);
    action_circle = makeAction("Круг", Tools::Circle);
    action_line = makeAction("Отрезок", Tools::Line);
    action_choose->setChecked(true);

    action_setColor = new QAction("Цвет", this);
    connect(action_setColor, &QAction::triggered, this, &MainWindow::chooseColor);

    action_delete = new QAction("Удалить выделенные объекты", this);
    action_delete->setShortcut(Qt::Key_Delete);
    connect(action_delete, &QAction::triggered, this, &MainWindow::deleteSelectedObjects);

    action_select_all = new QAction("Выделить все объекты", this);
    action_select_all->setShortcut(QKeySequence::SelectAll);
    connect(action_select_all, &QAction::triggered, this, &MainWindow::selectAllObjects);

    action_make_group = new QAction("Новая группа", this);
    action_make_group->setShortcut(QKeySequence(Qt::CTRL | Qt::Key_G));
    connect(action_make_group, &QAction::triggered, this, &MainWindow::makeObjectGroup);

    action_delete_groups = new QAction("Удалить выделенные группы", this);
    action_delete_groups->setShortcut(QKeySequence(Qt::CTRL | Qt::SHIFT | Qt::Key_G));
    connect(action_delete_groups, &QAction::triggered, this, &MainWindow::deleteObjectGroup);

    action_save = new QAction("Сохранить проект", this);
    action_save->setShortcut(QKeySequence::Save);
    connect(action_save, &QAction::triggered, this, &MainWindow::saveProject);

    action_load = new QAction("Загрузить проект", this);
    action_load->setShortcut(QKeySequence::Open);
    connect(action_load, &QAction::triggered, this, &MainWindow::loadProject);

    action_undo = new QAction(style()->standardIcon(QStyle::SP_ArrowBack), "Отмена", this);
    action_undo->setShortcut(QKeySequence::Undo);
    action_undo->setEnabled(false);
    connect(action_undo, &QAction::triggered, command_history.get(), &History::unexecute);

    action_arrow = makeAction(QStringLiteral("Стрелка"), Tools::Arrow);
    action_bidirection_arrow = makeAction(QStringLiteral("Двунаправленная стрелка"), Tools::BidirectionArrow);

    action_copy = new QAction(QStringLiteral("Копировать"), this);
    action_copy->setShortcut(QKeySequence::Copy);
    connect(action_copy, &QAction::triggered, this, &MainWindow::copyObjects);

    action_cut = new QAction(QStringLiteral("Вырезать"), this);
    action_cut->setShortcut(QKeySequence::Cut);
    connect(action_cut, &QAction::triggered, this, &MainWindow::cutObjects);

    action_paste = new QAction(QStringLiteral("Вставить"), this);
    action_paste->setShortcut(QKeySequence::Paste);
    connect(action_paste, &QAction::triggered, this, &MainWindow::pasteObjects);    

    action_quit = new QAction("Выход", this);
    action_quit->setShortcut(QKeySequence::Quit);
    connect(action_quit, &QAction::triggered, this, &QWidget::close);
}

void MainWindow::createToolBar(){
    QToolBar* tool_bar = addToolBar("Функции");
    tool_bar->setMovable(false);

    tool_bar->addAction(action_undo);
    tool_bar->addSeparator();
    tool_bar->addAction(action_choose);
    tool_bar->addAction(action_arrow);
    tool_bar->addAction(action_bidirection_arrow);
    tool_bar->addSeparator();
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
    menu_objects->addSeparator();
    menu_objects->addAction(action_arrow);
    menu_objects->addAction(action_bidirection_arrow);

    QMenu* menu_edit = menuBar()->addMenu("Редактирование");

    menu_edit->addAction(action_undo);
    menu_edit->addAction(action_copy);
    menu_edit->addAction(action_cut);
    menu_edit->addAction(action_paste);
    menu_edit->addSeparator();
    menu_edit->addAction(action_setColor);
    menu_edit->addAction(action_delete);
    menu_edit->addAction(action_select_all);

    QMenu* menu_view = menuBar()->addMenu(QStringLiteral("Вид"));
    menu_view->addAction(tree_dock->toggleViewAction());
    menu_view->addAction(property_dock->toggleViewAction());
    menu_view->addAction(action_history);

    QMenu* menu_app = menuBar()->addMenu("Приложение");

    menu_app->addAction(action_save);
    menu_app->addAction(action_load);
    menu_app->addAction(action_quit);
}

void MainWindow::chooseColor(){
    QColor color = QColorDialog::getColor(state->getDefaultColor(), this, "Цвет");
    if (!color.isValid()){
        return;
    }
    startCommand(std::make_unique<SetColorCommand>(*state, color));
}

void MainWindow::deleteSelectedObjects(){
    startCommand(std::make_unique<DeleteObjects>(*state));
}

void MainWindow::selectAllObjects(){
    startCommand(std::make_unique<Select>(*state, Option::SelectAll));
}

void MainWindow::makeObjectGroup(){
    startCommand(std::make_unique<MakeGroup>(*state), QStringLiteral("Выделите не менее 2 объектов"));
}

void MainWindow::deleteObjectGroup(){
startCommand(std::make_unique<Ungroup>(*state), QStringLiteral("Выделите группу"));
}

void MainWindow::createHistory(){
    command_history_dock = new QDockWidget("История команд", this);
    auto* history_widget = command_history_dock;
    history_widget->setObjectName(QStringLiteral("command_history"));
    history_widget->setAllowedAreas(Qt::LeftDockWidgetArea | Qt::RightDockWidgetArea);
    command_history_widget = new QListWidget(history_widget);
    command_history_widget->setSelectionMode(QAbstractItemView::NoSelection);
    command_history_widget->setFocusPolicy(Qt::NoFocus);
    command_history_widget->setWordWrap(true);
    history_widget->setWidget(command_history_widget);
    addDockWidget(Qt::LeftDockWidgetArea, history_widget);
    resizeDocks({history_widget}, {200}, Qt::Horizontal);
    action_history = history_widget->toggleViewAction();

    connect(command_history.get(), &History::historyChanged, this, [this]{
        action_undo->setEnabled(command_history->canUnexecute());
        command_history_widget->clear();
        command_history_widget->addItems(command_history->getCommandNames());
        command_history_widget->scrollToBottom();
    });
}

void MainWindow::createStatePanels(){
    tree_dock = new QDockWidget(QStringLiteral("Дерево объектов"), this);
    tree_dock->setObjectName(QStringLiteral("tree_dock"));
    auto* tree = new Tree(*state, *command_history, tree_dock);
    tree_dock->setWidget(tree);
    addDockWidget(Qt::LeftDockWidgetArea, tree_dock);
    connect(widget, &PaintBox::arrowToolChanged, tree, &Tree::setArrowPointClicked);
    connect(tree, &Tree::arrowPointClicked, widget, &PaintBox::createArrowWithEnd);
    connect(widget, &PaintBox::arrowMessageChanged, this, [this](const QString& message){
        statusBar()->showMessage(message);
    });

    property_dock = new QDockWidget(QStringLiteral("Панель свойств"), this);
    property_dock->setObjectName(QStringLiteral("property_dock"));
    property_dock->setWidget(new PropertyPanel(*state, *command_history, *widget, property_dock));
    splitDockWidget(command_history_dock, property_dock, Qt::Vertical);
    resizeDocks({tree_dock, property_dock}, {215, 260}, Qt::Horizontal);
    resizeDocks({command_history_dock, property_dock}, {320, 245}, Qt::Vertical);
}

void MainWindow::copyObjects(){
    startCommand(std::make_unique<Copy>(*state, *QApplication::clipboard()), QStringLiteral("Выделите объекты для копирования"));
}

void MainWindow::cutObjects(){
    startCommand(std::make_unique<Cut>(*state, *QApplication::clipboard()), QStringLiteral("Выделите объекты для вырезания"));
}

void MainWindow::pasteObjects(){
    startCommand(std::make_unique<Paste>(*state, *factory, *QApplication::clipboard(), widget->getBorders()), QStringLiteral("Нет объектов для вставки"));
}

bool MainWindow::startCommand(std::unique_ptr<Command> command, const QString& fail_message){
    const bool execute_flag = command_history->execute(std::move(command));
    if (!execute_flag && !fail_message.isEmpty()){
        statusBar()->showMessage(fail_message, 3000);
    }
    return execute_flag;
}

void MainWindow::saveProject(){
    const QString file_name = QFileDialog::getSaveFileName(this, "Сохранить проект", QString(), "Текстовый файл (*.txt)");
    if (file_name.isEmpty()){
        return;
    }
    if (startCommand(std::make_unique<Save>(*state, file_name), "Файл не сохранён")){
        statusBar()->showMessage("Файл сохранён: " + file_name, 3000);
    }
}

void MainWindow::loadProject(){
    const QString file_name = QFileDialog::getOpenFileName(this, "Загрузить проект", QString(), "Текстовый файл (*.txt)");
    if (file_name.isEmpty()){
        return;
    }
    if (startCommand(std::make_unique<Load>(*state, *factory, file_name, widget->getBorders()), "Файл не загружен")){
        statusBar()->showMessage("Файл загружен: " + file_name, 3000);
    }
}

MainWindow::~MainWindow()
{
    delete tree_dock;
    delete property_dock;
    delete takeCentralWidget();
    command_history.reset();
    delete ui;
}
