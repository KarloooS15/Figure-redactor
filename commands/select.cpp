#include "select.h"
#include "container.h"

Select::Select(Container& state, Option option, Object* current_object):
    state(state), option(option), current_object(current_object), selection(state){}

QString Select::getCommandName() const{
    switch(option){
        case Option::SetSelection:
            return QStringLiteral("Изменение выделения");
        case Option::SelectAll:
            return QStringLiteral("Выделение всех объектов");
        case Option::DeleteSelection:
            return QStringLiteral("Снятие выделения");
    }
    return{};
}

bool Select::execute(){
    selection.collect();
    switch (option)
    {
    case Option::SetSelection:
        state.setSelection(current_object);
        break;
    case Option::SelectAll:
        state.selectAllElements();
        break;
    case Option::DeleteSelection:
        state.deleteSelection();
        break;
    }
    return true;
}

void Select::unexecute(){
    selection.unexecute();
}

bool Select::haveChange() const{
    return selection.haveChange();
}