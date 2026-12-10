#pragma once
#include "observer.h"
#include <QHash>
#include <QPointer>
#include <QWidget>

class History;
class Object;
class PaintBox;
class QFormLayout;
class QLabel;
class QMetaProperty;

class PropertyPanel: public QWidget, public Observer{
private:
    void rebuild(Object* object);
    void getValuesFromObject();
    QWidget* createPropertyWidget(const QMetaProperty& current_property);
    void applyChange(const QByteArray& property_name, const QVariant& new_property_value);

    Container& state;
    History& command_history;
    const PaintBox& paint_box;
    QFormLayout* form;
    QLabel* message;
    QPointer<Object> current_object;
    QHash<QByteArray, QWidget*> properties;

public:
    PropertyPanel(Container& state, History& command_history, const PaintBox& paint_box, QWidget* parent = nullptr);
    ~PropertyPanel() override;
    void stateUpdated(const Container& state) override;

};