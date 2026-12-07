#include "ungroup.h"
#include "container.h"
#include "group.h"
#include <utility>

Ungroup::Ungroup(Container& state): 
    state(state){}

Ungroup::~Ungroup() = default;

QString Ungroup::getCommandName() const{
    return QStringLiteral("Разгруппировка");
}

bool Ungroup::execute(){
    const auto& objects = state.getContainer();
    for (int i = objects.size(); i>0; --i){
        int curr_position = i-1;
        auto* test_group = dynamic_cast<Group*>(objects[curr_position]);
        if (!test_group || !test_group->getSelect()){
            continue;
        }

        ungrouped_group group_state{curr_position, {}, test_group->getSize(), {}};
        for (const Object* obj: test_group->getObjects()){
            group_state.selections.push_back(obj->getSelect());
        }

        auto get_group = state.getObject(curr_position);
        Object* released_group = get_group.release();
        Group* casted_group = static_cast<Group*>(released_group);
        group_state.group.reset(casted_group);

        auto group_objects = group_state.group->releaseObjects();
        for (int i=0; i<group_objects.size(); ++i){
            group_objects[i]->setSelect(true);
            state.insertObject(curr_position+i, std::unique_ptr<Object>(group_objects[i]));
        }
        ungrouped_groups.push_back(std::move(group_state));
    }
    return !ungrouped_groups.empty();
}

void Ungroup::unexecute(){
    for (auto group_state = ungrouped_groups.rbegin(); group_state != ungrouped_groups.rend(); ++group_state){
        for (const bool selection: group_state->selections){
            auto element = state.getObject(group_state->position);
            element->setSelect(selection);
            group_state->group->addObject(element.get());
            element.release();
        }
        group_state->group->Object::setSize(group_state->borders);
        state.insertObject(group_state->position, std::move(group_state->group));
    }
}