#include "selectcollect.h"
#include "container.h"
#include "objects.h"

void SelectCollector::collect(){
    prev_selections = state.getSelectedObjects();
}

bool SelectCollector::haveChange() const{
    return prev_selections != state.getSelectedObjects();
}

void SelectCollector::unexecute() const{
    state.deleteSelection();
    for (Object* object: prev_selections){
        object->setSelect(true);
    }
}