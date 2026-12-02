#pragma once
#include "command.h"
#include <QPointF>

class MouseCommand: public Command{
private:
    QPointF last_position;

protected:
    QPointF d;

public:
    explicit MouseCommand(const QPointF& position):
        last_position(position){}
    virtual void remember() = 0;
    bool move(const QPointF& new_position);
};
