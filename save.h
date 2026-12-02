#pragma once
#include "command.h"

class Container;

class Save: public Command{
private:
    const Container& state;
    QString file_name;

public:
    Save(const Container& state, const QString& file_name);
    QString getCommandName() const override;
    bool execute() override;
    void unexecute() override;
    bool haveChange() const override;

};
