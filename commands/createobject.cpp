#include "createobject.h"
#include "container.h"
#include "factory.h"
#include "objects.h"
#include <memory>

CreateObject::CreateObject(Container& state, const Factory& factory, const QString& code, const QString& name, const QRectF& size, const QRectF& borders):
    state(state), factory(factory), code(code), name(name), size(size), borders(borders), collector(state){}

QString CreateObject::getCommandName() const{
    return QStringLiteral("Создание объекта (%1)").arg(name);
}

bool CreateObject::execute(){
    std::unique_ptr<Object> new_object(factory.createObject(code));
    if (!new_object){
        return false;
    }
    collector.collect();
    pos = state.getContainer().size();
    new_object->setSize(size);
    new_object->setColor(state.getDefaultColor());
    state.addObject(new_object.get(), borders);
    state.selectElement(new_object.release());
    return true;
}

void CreateObject::unexecute(){
    state.getObject(pos);
    collector.unexecute();
}