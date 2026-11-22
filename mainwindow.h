#pragma once
#include <QMainWindow>
#include "paintbox.h"
#include "figures.h"

class Container;
class QAction;
class QActionGroup;

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:
    void chooseColor();
    void deleteSelected();
    void selectAllObjects();
    void saveProject();
    void loadProject();
    void makeNewGroup();
    void deleteGroups();

private:
    void createActions();
    void createToolBar();
    void createMenu();

    Container* storage = nullptr;
    PaintBox* widget = nullptr;
    ObjectFactory factory;

    QAction* makeAction(const QString& text, Tool tool);
    QActionGroup* tool_group = nullptr;
    QAction* action_choose = nullptr;
    QAction* action_line = nullptr;
    QAction* action_ellipse = nullptr;
    QAction* action_circle = nullptr;
    QAction* action_rectangle = nullptr;
    QAction* action_square = nullptr;
    QAction* action_setColor = nullptr;
    QAction* action_delete = nullptr;
    QAction* action_select_all = nullptr;
    QAction* action_quit = nullptr;
    QAction* action_make_group = nullptr;
    QAction* action_delete_groups = nullptr;
    QAction* action_save = nullptr;
    QAction* action_load = nullptr;

    Ui::MainWindow *ui;
};
