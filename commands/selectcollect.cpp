#include "selectcollect.h"
#include "container.h"
#include "objects.h"

namespace{
    std::vector<QUuid> getSelectedIndexArray(const Container& state){
        std::vector<QUuid> selected_index_array;
        for (const Object* object: state.getSelectedNodes()){
            selected_index_array.push_back(object->getId());
        }
        return selected_index_array;
    }
}

void SelectCollector::collect(){
    prev_selections = getSelectedIndexArray(state);
}

bool SelectCollector::haveChange() const{
    return prev_selections != getSelectedIndexArray(state);
}

void SelectCollector::unexecute() const{
    state.replaceSelection(prev_selections);
}