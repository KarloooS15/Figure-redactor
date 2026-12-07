#include "mousemove.h"
#include "container.h"
#include "objects.h"

MouseMove::MouseMove(Container& state, Object& moved_object, const QPointF& last_position, const QRectF& borders):
    MouseCommand(last_position), state(state), moved_object(moved_object), borders(borders), select(state) {}

QString MouseMove::getCommandName() const{
    return move_flag ? QStringLiteral("Перемещение мышью") : QStringLiteral("Выделение объекта");
}

void MouseMove::remember(){
    select.collect();
    if (!moved_object.getSelect()){
        size.collect(moved_object);
        return;
    }
    for (Object* obj: state.getSelectedObjects()){
        size.collect(*obj);
    }
}

bool MouseMove::execute(){
    if (!moved_object.getSelect()){
        state.selectElement(&moved_object);
    }
    int d_x = static_cast<int>(d.x());
    int d_y = static_cast<int>(d.y());
    if ((d_x == 0 && d_y == 0) || !state.moveObjects(d_x, d_y, borders)){
        return false;
    }
    move_flag = true;
    return true;
}

bool MouseMove::haveChange() const{
    return select.haveChange() || size.haveChange();
}

void MouseMove::unexecute(){
    size.unexecute();
    select.unexecute();
}
