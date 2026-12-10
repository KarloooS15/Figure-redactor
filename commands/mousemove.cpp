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
    const auto source_objects = moved_object.getSelect()? state.getSelectedObjects(): std::vector<Object*>{&moved_object};
    for (Object* obj: state.collectMovedObjects(source_objects)){
        size.collect(*obj);
    }
}

bool MouseMove::execute(){
    if (!moved_object.getSelect()){
        state.selectElement(&moved_object);
        return true;
    }
    if (d.isNull()){
        return state.setFocusToRoot(moved_object);
    }
    if (moved_object.getArrowPoints() || !state.moveObjectsVector(state.getSelectedObjects(), d, borders)){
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
