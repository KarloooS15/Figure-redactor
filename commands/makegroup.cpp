#include "makegroup.h"
#include "container.h"
#include "group.h"
#include <memory>
#include <utility>

MakeGroup::MakeGroup(Container& state):
    state(state){}

QString MakeGroup::getCommandName() const{
    return QStringLiteral("Группировка");
}

bool MakeGroup::execute(){
    const auto& objects = state.getContainer();
    for (int i=0; i<objects.size(); ++i){
        if(objects[i]->getSelect()){
            positions.push_back(i);
        }
    }
    if (positions.size() < 2){
        return false;
    }
    auto new_group = std::make_unique<Group>();
    for (int i=0; i<positions.size(); ++i){
        auto object = state.getObject(positions[i] - i);
        new_group->addObject(object.get());
        object.release();
    }
    new_group->setSelect(true);
    group_pos = objects.size();
    state.insertObject(group_pos, std::move(new_group));
    return true;
}

void MakeGroup::unexecute(){
    const auto group = state.getObject(group_pos);
    const std::vector<Object*> group_objects = static_cast<Group&>(*group).releaseObjects();
    for (int i=0; i<positions.size(); ++i){
        state.insertObject(positions[i], std::unique_ptr<Object>(group_objects[i]));
    }

}