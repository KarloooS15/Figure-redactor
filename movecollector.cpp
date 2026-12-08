#include "movecollector.h"
#include "objects.h"

MoveCollector::MoveCollector(const std::vector<Object*>& objects): 
    index_array(objects){
    for (const Object* object: objects){
        object->subscribe_to_move_collector(*this);
    }
}

void MoveCollector::subscribe(const QUuid& subject, const MovedObserver& moved_observer){
    if (index_array.find(subject)){
        moved_observers[subject].push_back(&moved_observer);
    }
}

void MoveCollector::include(const QUuid& object_id){
    Object* root = index_array.get_root(object_id);
    if (root && !root->getArrowPoints() && !included_objects.contains(root)){
        included_objects.insert(root);
        collected_objects.push_back(root);
    }
}

void MoveCollector::notify(const Object& subject){
    const auto subscribers = moved_observers.constFind(subject.getId());
    if (subscribers != moved_observers.cend()){
        for (const MovedObserver* subscriber: subscribers.value()){
            subscriber->objectMove(subject, *this);
        }
    }
    for (const Object* children: subject.getChildrens()){
        notify(*children);
    }
}

std::vector<Object*> MoveCollector::collect(const std::vector<Object*>& sources_objects){
    collected_objects.clear();
    included_objects.clear();
    for (const Object* source_object: sources_objects){
        include(source_object->getId());
    }
    for (std::size_t i = 0; i < collected_objects.size(); ++i){
        notify(*collected_objects[i]);
    }
    return collected_objects;
}
