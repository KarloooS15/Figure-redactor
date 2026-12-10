#include "stateindex.h"
#include "objects.h"

StateIndex::StateIndex(const std::vector<Object*>& objects){
    for (Object* object: objects){
        add_root(*object, *object);
    }
}

void StateIndex::add_root(Object& object, Object& root){
    if (objects_with_roots.contains(object.getId())){
        unique_flag = false;
    }
    objects_with_roots.insert(object.getId(), {&object, &root});
    for (Object* obj: object.getChildrens()){
        add_root(*obj, root);
    }
}

Object* StateIndex::find(const QUuid& id) const{
    return objects_with_roots.value(id, {nullptr, nullptr}).object;
}

Object* StateIndex::get_root(const QUuid& id) const{
    return objects_with_roots.value(id, {nullptr, nullptr}).root;
}
