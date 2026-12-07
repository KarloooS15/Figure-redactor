#pragma once
#include "mouse.h"
#include "sizecollect.h"

enum class ResizePoint;

class MouseResize: public MouseCommand{
private:
    Object& resized_object;
    ResizePoint point;
    QRectF borders;
    SizeCollector size;

public:
    MouseResize(Object& resized_object, ResizePoint point, const QPointF& last_position, const QRectF& borders);
    QString getCommandName() const override;
    void remember() override;
    bool execute() override;
    void unexecute() override;
    bool haveChange() const override;

};