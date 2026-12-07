#include "deleteobjects.h"
#include "container.h"
#include "objects.h"
#include <utility>

DeleteObjects::DeleteObjects(Container& state):
    state(state){}

DeleteObjects::~DeleteObjects() = default;

QString DeleteObjects::getCommandName() const{
    return QStringLiteral("Удаление выделенных объектов");
}

bool DeleteObjects::execute(){
    deleted_objects.reserve(state.getSelectedObjects().size());
    for (int i = state.getContainer().size(); i>0; --i){
        if (state.getContainer()[i-1]->getSelect()){
            deleted_objects.push_back({i-1, state.getObject(i-1)});
        }
    }
    return true;
}

void DeleteObjects::unexecute(){
    for (auto it = deleted_objects.rbegin(); it != deleted_objects.rend(); ++it){
        state.insertObject(it->pos, std::move(it->object));
    }
}

bool DeleteObjects::haveChange() const{
    return !deleted_objects.empty();
}
