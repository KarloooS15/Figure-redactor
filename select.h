#pragma once
#include "command.h"
#include "selectcollect.h"

enum class Option{
    SetSelection, SelectAll, DeleteSelection
};

class Select: public Command{
private:
    Container& state;
    Option option;
    Object* current_object;
    SelectCollector selection;
    
public:
    Select(Container& state, Option option, Object* current_object = nullptr);
    QString getCommandName() const override;
    bool execute() override;
    void unexecute() override;
    bool haveChange() const override;

};
