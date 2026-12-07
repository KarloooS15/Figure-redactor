#include "mouseresize.h"
#include "objects.h"

MouseResize::MouseResize(Object& resized_object, ResizePoint point, const QPointF& last_position, const QRectF& borders):
    MouseCommand(last_position), resized_object(resized_object), point(point), borders(borders){}

QString MouseResize::getCommandName() const{
    return QStringLiteral("Изменение размера мышью");
}

void MouseResize::remember(){
    size.collect(resized_object);
}

bool MouseResize::execute(){
    if (d.isNull()){
        return false;
    }
    return resized_object.pointResize(point, d, borders);
}

void MouseResize::unexecute(){
    size.unexecute();
}

bool MouseResize::haveChange() const{
    return size.haveChange();
}