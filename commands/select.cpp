#include "select.h"
#include "container.h"

Select::Select(Container& state, Option option, Object* current_object):
    state(state), option(option), current_object(current_object), selection(state){}

Select::Select(Container& state, std::vector<QUuid> index_array):
    state(state), option(Option::replaceSelection), current_object(nullptr), index_array(std::move(index_array)), selection(state){} 

QString Select::getCommandName() const{
    switch(option){
        case Option::SetSelection:
        case Option::SelectAll:
            return QStringLiteral("Выделение всех объектов");
        case Option::DeleteSelection:
            return QStringLiteral("Снятие выделения");
        case Option::replaceSelection:
            return QStringLiteral("Изменение выделения");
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
    case Option::replaceSelection:
        state.replaceSelection(index_array);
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