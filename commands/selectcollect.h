#pragma once
#include <QUuid>
#include <vector>

class Container;
class Object;

class SelectCollector{
private:
    Container& state;
    std::vector<QUuid> prev_selections;

public:
    explicit SelectCollector(Container& state):
        state(state){}
    void collect();
    bool haveChange() const;
    void unexecute() const;
};
