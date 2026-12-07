#pragma once
#include "command.h"
#include <QRectF>
#include <memory>

class Container;
class Factory;

class Load: public Command{
private:
    Container& state;
    const Factory& factory;
    QString file_name;
    QRectF borders;
    std::unique_ptr<Container> prev_container;

public:
    Load(Container& state, const Factory& factory, const QString& file_name, const QRectF& borders);
    ~Load() override;
    QString getCommandName() const override;
    bool execute() override;
    void unexecute() override;
};
