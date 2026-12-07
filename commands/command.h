#pragma once
#include <QString>

class Command{
public:
    virtual ~Command() = default;
    virtual QString getCommandName() const = 0;
    virtual bool execute() = 0;
    virtual void unexecute() = 0;

    virtual bool haveUndo() const{
        return true;
    }
    virtual bool haveChange() const{
        return true;
    }
};
