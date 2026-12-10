#pragma once
#include "command.h"

class Container;
class QClipboard;

class Copy: public Command{
private:
    const Container& state;
    QClipboard& clipboard;

public:
    Copy(const Container& state, QClipboard& clipboard);
    QString getCommandName() const override;
    bool execute() override;
    void unexecute() override;
    bool haveChange() const override{
        return false;
    }
    bool haveUndo() const override{
        return false;
    }
};