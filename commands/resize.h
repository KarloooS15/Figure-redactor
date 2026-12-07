#pragma once
#include "command.h"
#include "sizecollect.h"
#include <QPoint>

class Container;

class Resize: public Command{
private:
    Container& state;
    QPoint d;
    QRectF borders;
    SizeCollector size;

public:
    Resize(Container& state, const QPoint& d, const QRectF& borders);
    QString getCommandName() const override;
    bool execute() override;
    void unexecute() override;
    bool haveChange() const override;

};
