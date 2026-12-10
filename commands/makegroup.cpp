#include "makegroup.h"
#include "container.h"
#include "group.h"
#include <memory>
#include <utility>

MakeGroup::MakeGroup(Container& state):
    state(state), collector(state){}

QString MakeGroup::getCommandName() const{
    return QStringLiteral("Группировка");
}

bool MakeGroup::execute(){
    const auto& objects = state.getContainer();
    for (int i=0; i<objects.size(); ++i){
        if(objects[i]->getSelect() && !objects[i]->getArrowPoints()){
            positions.push_back(i);
        }
    }
    if (positions.size() < 2){
        return false;
    }
    collector.collect();
    auto new_group = std::make_unique<Group>();
    for (int i=0; i<positions.size(); ++i){
        auto object = state.getObject(positions[i] - i);
        object->setSelect(false);
        new_group->addObject(object.get());
        object.release();
    }
    Object* selected_group = new_group.get();
    group_pos = objects.size();
    state.insertObject(group_pos, std::move(new_group));
    state.selectElement(selected_group);
    return true;
}

void MakeGroup::unexecute(){
    const auto group = state.getObject(group_pos);
    const auto group_objects = static_cast<Group&>(*group).releaseObjects();
    for (int i=0; i<positions.size(); ++i){
        state.insertObject(positions[i], std::unique_ptr<Object>(group_objects[i]));
    }

}