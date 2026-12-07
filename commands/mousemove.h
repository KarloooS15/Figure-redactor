#pragma once
#include "mouse.h"
#include "sizecollect.h"
#include "selectcollect.h"

class MouseMove: public MouseCommand{
private:
    Container& state;
    Object& moved_object;
    QRectF borders;
    SelectCollector select;
    SizeCollector size;
    bool move_flag = false;

public:
    MouseMove(Container& state, Object& moved_object, const QPointF& last_position, const QRectF& borders);
    QString getCommandName() const override;
    void remember() override;
    bool execute() override;
    void unexecute() override;
    bool haveChange() const override;
};