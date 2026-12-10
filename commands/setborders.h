#pragma once
#include "command.h"
#include <QRectF>

class Container;

class SetBorders: public Command{
private:
    Container& state;
    QRectF borders;
    bool change_flag = false;

public:
    SetBorders(Container& state, const QRectF& borders);
    QString getCommandName() const override;
    bool execute() override;
    void unexecute() override;
    bool haveUndo() const override{
        return false;
    }
    bool haveChange() const override{
        return change_flag;
    }

};
