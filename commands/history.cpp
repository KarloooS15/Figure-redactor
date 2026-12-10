#include "history.h"
#include "command.h"
#include "mouse.h"
#include "container.h"
#include <utility>

History::History(Container& state, QObject* parent): QObject(parent), state(state){}
History::~History() = default;

bool History::execute(std::unique_ptr<Command> current_command){
    if (!current_command){
        return false;
    }
    finishMouseCommand();
    if (auto* mouse_command = dynamic_cast<MouseCommand*>(current_command.get())){
        mouse_command->remember();
        current_command.release();
        current_mouse_command.reset(mouse_command);
        if (current_mouse_command->execute()){
            containerChanged();
        }
        return true;
    }

    if (!current_command->execute()){
        return false;
    }

    if (completeCommand(std::move(current_command))){
        containerChanged();
    }
    return true;
}

bool History::updateMouseCommand(const QPointF& new_position){
    if (!current_mouse_command || !current_mouse_command->move(new_position)){
        return false;
    }
    containerChanged();
    return true;
}

void History::finishMouseCommand(){
    if (current_mouse_command){
        completeCommand(std::move(current_mouse_command));
    }
}

void History::unexecute(){
    finishMouseCommand();
    if (command_history.empty()){
        return;
    }
    command_history.back()->unexecute();
    command_history.pop_back();
    emit stateUnexecute();
    containerChanged();
    emit historyChanged();
}

bool History::canUnexecute() const{
    return !command_history.empty();
}

QStringList History::getCommandNames() const{
    QStringList titles;
    for (const auto& command: command_history){
        titles.append(command->getCommandName());
    }
    return titles;
}

void History::containerChanged(){
    state.notifyObservers();
    emit stateChanged();
}

bool History::completeCommand(std::unique_ptr<Command> finished_command){
    if (!finished_command->haveChange()){
        return false;
    }
    if (finished_command->haveUndo()){
        command_history.push_back(std::move(finished_command));
        emit historyChanged();
    }
    return true;
}
