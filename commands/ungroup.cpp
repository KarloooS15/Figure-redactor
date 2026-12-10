#include "ungroup.h"
#include "container.h"
#include "group.h"
#include <utility>

Ungroup::Ungroup(Container& state): 
    state(state), select_collector(state){}

Ungroup::~Ungroup() = default;

QString Ungroup::getCommandName() const{
    return QStringLiteral("Разгруппировка");
}

bool Ungroup::execute(){
    select_collector.collect();
    QHash<QUuid, std::vector<QUuid>> group_childrens;
    const auto& objects = state.getContainer();
    for (std::size_t i = objects.size(); i>0; --i){
        std::size_t curr_position = i-1;
        auto* test_group = dynamic_cast<Group*>(objects[curr_position]);
        if (!test_group || !test_group->getSelect()){
            continue;
        }

        ungrouped_group group_state{curr_position, {}, test_group->getChildrens().size()};
        auto childrens_index_array = group_childrens[test_group->getId()];
        for (const Object* obj: test_group->getChildrens()){
            childrens_index_array.push_back(obj->getId());
        }

        group_state.group.reset(static_cast<Group*>(state.getObject(curr_position).release()));

        auto group_objects = group_state.group->releaseObjects();
        auto inserted_childrens = group_state.group->releaseObjects();
        for (std::size_t i=0; i<inserted_childrens.size(); ++i){
            inserted_childrens[i]->setSelect(true);
            state.insertObject(curr_position+i, std::unique_ptr<Object>(inserted_childrens[i]));
        }
        ungrouped_groups.push_back(std::move(group_state));
    }
    if (ungrouped_groups.empty()){
        return false;
    }
    replaceArrows(group_childrens);
    state.useRootSelect();
    return true;
}

void Ungroup::replaceArrows(const QHash<QUuid, std::vector<QUuid>>& group_childrens){
    if (group_childrens.isEmpty()){
        return;
    }
    for (std::size_t i = state.getContainer().size(); i>0; --i){
        const std::size_t curr_position = i-1;
        const ArrowPoints* arrow_points = state.getContainer()[curr_position]->getArrowPoints();
        if (!arrow_points || (!group_childrens.contains(arrow_points->start) && !group_childrens.contains(arrow_points->end))){
            continue;
        }
        const auto starts = group_childrens.value(arrow_points->start, {arrow_points->start});
        const auto ends = group_childrens.value(arrow_points->end, {arrow_points->end});
        auto original_arrow = state.getObject(curr_position);
        std::size_t inserted_arrows = 0;
        for (const QUuid& start_object: starts){
            for (const QUuid& end_object: ends){
                if (start_object != end_object){
                    state.insertObject(curr_position + inserted_arrows++, original_arrow->duplicateArrowPoints({start_object, end_object}));
                }
            }
        }
        replaced_arrows.push_back({curr_position, inserted_arrows, std::move(original_arrow)});
    }
}

void Ungroup::unexecute(){
    for (auto group_state = replaced_arrows.rbegin(); group_state!= replaced_arrows.rend(); ++group_state){
        for (std::size_t i=0; i < group_state->count; ++i){
            state.getObject(group_state->position);
        }
        state.insertObject(group_state->position, std::move(group_state->original_arrow));
    }

    for (auto group_state = ungrouped_groups.rbegin(); group_state != ungrouped_groups.rend(); ++group_state){
        for (std::size_t i=0; i<group_state->childrens_count; ++i){
            auto children = state.getObject(group_state->position);
            children->setSelect(false);
            group_state->group->addObject(children.get());
            children.release();
        }
        state.insertObject(group_state->position, std::move(group_state->group));
    }
}