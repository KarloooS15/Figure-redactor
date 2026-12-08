#pragma once
#include "stateindex.h"
#include <QSet>

class MoveCollector;

class MovedObserver{
public:
    virtual ~MovedObserver()=default;
    virtual void objectMove(const Object& source_object, MoveCollector& move_collector) const = 0;
};

class MoveCollector{
private:
    void notify(const Object& subject);

    StateIndex index_array;
    QHash<QUuid, std::vector<const MovedObserver*>> moved_observers;
    QSet<Object*> included_objects;
    std::vector<Object*> collected_objects;

public:
    explicit MoveCollector(const std::vector<Object*>& objects);
    void subscribe(const QUuid& subject, const MovedObserver& moved_observer);
    void include(const QUuid& object_id);
    std::vector<Object*> collect(const std::vector<Object*>& sources_objects);
};
