#include "move.h"
#include "container.h"

Move::Move(Container& state, const QPoint& d, const QRectF& borders):
    state(state), d(d), borders(borders){}

QString Move::getCommandName() const{
    return QStringLiteral("Перемещение");
}

bool Move::execute(){
    for (Object* obj: state.collectMovedObjects(state.getSelectedObjects())){
        size.collect(*obj);
    }
    state.moveObjects(d.x(), d.y(), borders);
    return true;
}

void Move::unexecute(){
    size.unexecute();
}

bool Move::haveChange() const{
    return size.haveChange();
}