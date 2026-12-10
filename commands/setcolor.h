#pragma once
#include "command.h"
#include <QColor>
#include <vector>

class Container;
class Object;

class SetColorCommand: public Command{
private:
    struct prev_color{
        Object* object;
        QColor color;
    };
    Container& state;
    QColor new_color;
    QColor prev_default_color;
    std::vector<prev_color> prev_colors_array;

public:
    SetColorCommand(Container& state, const QColor& new_color);
    QString getCommandName() const override;
    bool execute() override;
    void unexecute() override;
    bool haveChange() const override;
};
