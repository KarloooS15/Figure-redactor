#pragma once
#include "command.h"
#include "sizecollect.h"
#include <QByteArray>
#include <QColor>
#include <QMetaProperty>
#include <QRectF>
#include <QUuid>
#include <QVariant>

class Container;
class GeometryObject;
class Object;

class SetProperty: public Command{
private:
    struct prev_color{
        Object* object;
        QColor color;
    };
    bool propertyMove(GeometryObject& object);
    bool propertyResize(GeometryObject& object, GeometryObject& root);

    Container& state;
    QUuid object_id;
    QByteArray property_name;
    QVariant property_value;
    QRectF borders;
    Object* object = nullptr;
    QMetaProperty property;
    QVariant prev_value;
    SizeCollector size_collector;
    std::vector<prev_color> prev_colors;
    bool change_flag = false;

public:
    SetProperty(Container& state, const QUuid& object_id, const QByteArray& property_name, const QVariant property_value, const QRectF& borders);
    QString getCommandName() const override;
    bool execute() override;
    void unexecute() override;
    bool haveChange() const override{
        return change_flag;
    }

};