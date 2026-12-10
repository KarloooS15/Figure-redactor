#pragma once
#include <QObject>
#include <QStringList>
#include <memory>
#include <vector>

class Command;
class Container;
class MouseCommand;
class QPointF;

class History: public QObject{
    Q_OBJECT

private:
    void containerChanged();
    Container& state;
    bool completeCommand(std::unique_ptr<Command> finished_command);
    std::vector<std::unique_ptr<Command>> command_history;
    std::unique_ptr<MouseCommand> current_mouse_command;

signals:
    void stateChanged();
    void stateUnexecute();
    void historyChanged();

public:
    explicit History(Container& state, QObject* parent = nullptr);
    ~History() override;
    bool execute(std::unique_ptr<Command> current_command);
    bool updateMouseCommand(const QPointF& new_position);
    void finishMouseCommand();
    void unexecute();
    bool canUnexecute() const;
    QStringList getCommandNames() const;

};
