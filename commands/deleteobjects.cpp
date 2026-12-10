#include "deleteobjects.h"
#include "container.h"
#include "objects.h"
#include <utility>

DeleteObjects::DeleteObjects(Container& state):
    state(state), collector(state){}

DeleteObjects::~DeleteObjects() = default;

QString DeleteObjects::getCommandName() const{
    return QStringLiteral("Удаление выделенных объектов");
}

bool DeleteObjects::execute(){
    collector.collect();
    const auto deleted_positions = state.selectRemovePositions();
    deleted_objects.reserve(deleted_positions.size());
    for (auto i = deleted_positions.rbegin(); i != deleted_positions.rend(); ++i){
        deleted_objects.push_back({*i, state.getObject(*i)});
    }
    state.useRootSelect();
    return true;
}

void DeleteObjects::unexecute(){
    for (auto it = deleted_objects.rbegin(); it != deleted_objects.rend(); ++it){
        state.insertObject(it->pos, std::move(it->object));
    }
    collector.unexecute();
}

bool DeleteObjects::haveChange() const{
    return !deleted_objects.empty();
}
