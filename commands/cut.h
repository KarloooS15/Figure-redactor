#pragma once
#include "deleteobjects.h"

class QClipboard;

class Cut: public Command{
private:
    Container& state;
    QClipboard& clipboard;
    DeleteObjects delete_command;

public:
    Cut(Container& state, QClipboard& clipboard);
    QString getCommandName() const override;
    bool execute() override;
    void unexecute() override;
    bool haveChange() const override;

};