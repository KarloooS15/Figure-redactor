#pragma once
#include "command.h"
#include "selectcollect.h"
#include <vector>

class Container;

class MakeGroup: public Command{
private:
    Container& state;
    SelectCollector collector;
    std::vector<int> positions;
    int group_pos = 0;

public:
    explicit MakeGroup(Container& state);
    QString getCommandName() const override;
    bool execute() override;
    void unexecute() override;
};
