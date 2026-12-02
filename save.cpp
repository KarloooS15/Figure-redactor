#include "save.h"
#include "container.h"

Save::Save(const Container& state, const QString& file_name):
    state(state), file_name(file_name){}

QString Save::getCommandName() const{
    return QStringLiteral("Сохранение файла (нельзя отменить)");
}

bool Save::execute(){
    return state.saveContainter(file_name);
}

void Save::unexecute(){}

bool Save::haveChange() const{
    return false;
}
