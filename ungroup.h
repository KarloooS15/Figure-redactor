#pragma once
#include "command.h"
#include <QRectF>
#include <memory>
#include <vector>

class Container;
class Group;

class Ungroup: public Command{
private:
    struct ungrouped_group{
        int position;
        std::unique_ptr<Group> group;
        QRectF borders;
        std::vector<bool> selections;
    };
    Container& state;
    std::vector<ungrouped_group> ungrouped_groups;

public:
    explicit Ungroup(Container& state);
    ~Ungroup() override;
    QString getCommandName() const override;
    bool execute() override;
    void unexecute() override;
};
