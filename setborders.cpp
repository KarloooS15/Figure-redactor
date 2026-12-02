#include "setborders.h"
#include "container.h"

SetBorders::SetBorders(Container& state, const QRectF& borders):
    state(state), borders(borders){}

QString SetBorders::getCommandName() const{
    return QStringLiteral("Подгонка под размеры холста (нельзя отменить)");
}

bool SetBorders::execute(){
    change_flag = state.setToBorders(borders);
    return true;
}

void SetBorders::unexecute(){}