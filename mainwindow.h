#pragma once
#include <QMainWindow>
#include <memory>

class Command;
class History;
class Container;
class Factory;
class PaintBox;
class QAction;
class QActionGroup;
class QListWidget;
class QDockWidget;
enum class Tools;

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
    void copyObjects();
    void cutObjects();
    void pasteObjects();
    void deleteSelectedObjects();
    void selectAllObjects();
    void makeObjectGroup();
    void deleteObjectGroup();
    void saveProject();
    void loadProject();

private:
    void createActions();
    void createToolBar();
    void createMenu();
    void createHistory();
    void createStatePanels();
    bool startCommand(std::unique_ptr<Command> command, const QString& fail_message = {});

    std::unique_ptr<Container> state;
    std::unique_ptr<Factory> factory;
    std::unique_ptr<History> command_history;
    PaintBox* widget = nullptr;
    QListWidget* command_history_widget = nullptr;
    QDockWidget* command_history_dock = nullptr;
    QDockWidget* tree_dock = nullptr;
    QDockWidget* property_dock = nullptr;

    QAction* makeAction(const QString& text, Tools tool);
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
    QAction* action_undo = nullptr;
    QAction* action_history = nullptr;
    QAction* action_arrow = nullptr;
    QAction* action_bidirection_arrow = nullptr;
    QAction* action_copy = nullptr;
    QAction* action_cut = nullptr;
    QAction* action_paste = nullptr;

    Ui::MainWindow *ui;
};
