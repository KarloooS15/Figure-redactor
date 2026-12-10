#include "resize.h"
#include "container.h"

Resize::Resize(Container& state, const QPoint& d, const QRectF& borders):
    state(state), d(d), borders(borders){}

QString Resize::getCommandName() const{
    return QStringLiteral("Изменение размера");
}

bool Resize::execute(){
    for (Object* obj: state.getSelectedObjects()){
        size.collect(*obj);
    }
    state.resizeObjects(d.x(), d.y(), borders);
    return true;
}

void Resize::unexecute(){
    size.unexecute();
}

bool Resize::haveChange() const{
    return size.haveChange();
}