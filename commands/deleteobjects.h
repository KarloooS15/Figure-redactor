#pragma once
#include "command.h"
#include <memory>
#include <vector>

class Container;
class Object;

class DeleteObjects: public Command{
private:
    struct deleted_object{
        int pos;
        std::unique_ptr<Object> object;
    };

    Container& state;
    std::vector<deleted_object> deleted_objects;

public:
    explicit DeleteObjects(Container& state);
    ~DeleteObjects() override;
    QString getCommandName() const override;
    bool execute() override;
    void unexecute() override;
    bool haveChange() const override;
};
