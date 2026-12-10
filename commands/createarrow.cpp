#include "createarrow.h"
#include "arrow.h"
#include "container.h"

CreateArrow::CreateArrow(Container& state, const QUuid& start_id, const QUuid& end_id, bool bidirection_flag):
    state(state), start_id(start_id), end_id(end_id), bidirection_flag(bidirection_flag), select_collector(state){}

QString CreateArrow::getCommandName() const{
    return bidirection_flag? QStringLiteral("Создание двунаправленной стрелки"): QStringLiteral("Создание однонаправленной стрелки");
}

bool CreateArrow::execute(){
    const StateIndex index_array(state.getContainer());
    const Object* start_object = index_array.find(start_id);
    const Object* end_object = index_array.find(end_id);
    if (!start_object || !end_object || start_object == end_object || start_object->getArrowPoints() || end_object->getArrowPoints()){
        return false;
    }

    auto new_arrow = std::make_unique<Arrow>(start_id, end_id, bidirection_flag);
    Object* selected_arrow = new_arrow.get();
    select_collector.collect();
    pos = state.getContainer().size();
    state.insertObject(pos, std::move(new_arrow));
    state.selectElement(selected_arrow);
    return true;
}

void CreateArrow::unexecute(){
    state.getObject(pos);
    select_collector.unexecute();
}
