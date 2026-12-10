#pragma once
#include "command.h"
#include "selectcollect.h"
#include <QHash>
#include <QUuid>
#include <QRectF>
#include <memory>
#include <vector>

class Container;
class Group;
class Object;

class Ungroup: public Command{
private:
    struct ungrouped_group{
        std::size_t position;
        std::unique_ptr<Group> group;
        std::size_t childrens_count;
    };
    struct replaced_arrow{
        std::size_t position;
        std::size_t count;
        std::unique_ptr<Object> original_arrow;
    };
    void replaceArrows(const QHash<QUuid, std::vector<QUuid>>& group_childrens);
    Container& state;
    SelectCollector select_collector;
    std::vector<ungrouped_group> ungrouped_groups;
    std::vector<replaced_arrow> replaced_arrows;

public:
    explicit Ungroup(Container& state);
    ~Ungroup() override;
    QString getCommandName() const override;
    bool execute() override;
    void unexecute() override;
};
