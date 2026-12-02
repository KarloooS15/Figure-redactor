#pragma once
#include "command.h"
#include "selectcollect.h"
#include <QRectF>

class Factory;

class CreateObject: public Command{
private:
    Container& state;
    const Factory& factory;
    QString code;
    QString name;
    QRectF size;
    QRectF borders;
    SelectCollector collector;
    int pos = 0;

public:
    CreateObject(Container& state, const Factory& factory, const QString& type, const QString& name, const QRectF& size, const QRectF& borders);
    QString getCommandName() const override;
    bool execute() override;
    void unexecute() override;
};
