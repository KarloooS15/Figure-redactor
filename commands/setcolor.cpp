#include "setcolor.h"
#include "container.h"
#include "objects.h"

SetColorCommand::SetColorCommand(Container& state, const QColor& new_color):
    state(state), new_color(new_color){}

QString SetColorCommand::getCommandName() const{
    return QStringLiteral("Изменение цвета");
}

bool SetColorCommand::execute(){
    prev_default_color = state.getDefaultColor();
    std::vector<Object*> prev_selected_objects;
    for (Object* object: state.getSelectedObjects()){
        object->collectObjects(prev_selected_objects);
    }

    for (Object* prev_selected_object: prev_selected_objects){
        if (prev_selected_object->getColor() != new_color){
            prev_colors_array.push_back({prev_selected_object, prev_selected_object->getColor()});
        }
    }

    state.setDefaultColor(new_color);
    state.setSelectColor(new_color);
    return true;
}

void SetColorCommand::unexecute(){
    state.setDefaultColor(prev_default_color);
    for (const auto& history: prev_colors_array){
        history.object->Object::setColor(history.color);
    }
}

bool SetColorCommand::haveChange() const{
    return prev_default_color != new_color || !prev_colors_array.empty();
}
