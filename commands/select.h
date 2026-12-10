#pragma once
#include "command.h"
#include "selectcollect.h"
#include <QUuid>

enum class Option{
    SetSelection, SelectAll, DeleteSelection, replaceSelection
};

class Select: public Command{
private:
    Container& state;
    Option option;
    Object* current_object;
    SelectCollector selection;
    std::vector<QUuid> index_array;
    
public:
    Select(Container& state, Option option, Object* current_object = nullptr);
    Select(Container& state, std::vector<QUuid> index_array);
    QString getCommandName() const override;
    bool execute() override;
    void unexecute() override;
    bool haveChange() const override;

};
