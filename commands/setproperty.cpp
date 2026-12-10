#include "setproperty.h"
#include "container.h"
#include "geometryobject.h"
#include "stateindex.h"
#include <vector>
#include <cmath>

namespace{
    bool canSetSize(GeometryObject& object, const QRectF& new_object_size, const QRectF& borders){
        if (new_object_size.width() < Object::minimum_size || new_object_size.height() < Object::minimum_size || !borders.contains(new_object_size)){
            return false;
        }
        const QRectF old_size = object.getSize();
        const qreal k_width = new_object_size.width() / old_size.width();
        const qreal k_height = new_object_size.height() / old_size.height();
        std::vector<Object*> childrens;
        object.collectObjects(childrens);
        for (const Object* children: childrens){
            if (children == &object){
                continue;
            }
            const QRectF children_size = children->getSize();
            if (children_size.width()*k_width < Object::minimum_size || children_size.height() * k_height < Object::minimum_size){
                return false;
            }
        }
        return true;
    }
}

SetProperty::SetProperty(Container& state, const QUuid& object_id, const QByteArray& property_name, const QVariant property_value, const QRectF& borders):
    state(state), object_id(object_id), property_name(property_name), property_value(property_value), borders(borders){}

QString SetProperty::getCommandName() const{
    return QStringLiteral("Изменение свойства в панели");
}

bool SetProperty::execute(){
    const StateIndex index_array(state.getContainer());
    object = index_array.find(object_id);
    Object* object_root = index_array.get_root(object_id);
    if(!object){
        return false;
    }
    const QMetaObject* meta_object = object->metaObject();
    int property_index = meta_object->indexOfProperty(property_name.constData());
    if (property_index < Object::staticMetaObject.propertyOffset()){
        return false;
    }
    property = meta_object->property(property_index);
    if (!property.isWritable()){
        return false;
    }
    prev_value = property.read(object);
    if (prev_value == property_value){
        return true;
    }

    if (auto* figure = qobject_cast<GeometryObject*>(object)){
        if (property_name == "x" || property_name == "y"){
            change_flag = propertyMove(*figure);
            return change_flag;
        }
        if (property_name == "width" || property_name == "height"){
            auto* figure_root = qobject_cast<GeometryObject*>(object_root);
            change_flag = figure_root && propertyResize(*figure, *figure_root);
            return change_flag;
        }
    }
    if (property_name == "color"){
        if (!property_value.value<QColor>().isValid()){
            return false;
        }
        std::vector<Object*> childrens;
        object = object_root;
        object->collectObjects(childrens);
        for (Object* children: childrens){
            prev_colors.push_back({children, children->Object::getColor()});
        }
    }
    change_flag = property.write(object, property_value);
    return change_flag;
}

bool SetProperty::propertyMove(GeometryObject& object){
    bool flag = false;
    const qreal new_coord = property_value.toDouble(&flag);
    if(!flag || !std::isfinite(new_coord)){
        return false;
    }
    const qreal diff = new_coord - prev_value.toDouble();
    const QPointF d = property_name=="x"? QPointF(diff, 0): QPointF(0, diff);
    const std::vector<Object*> source_array{&object};
    for (Object* target: state.collectMovedObjects(source_array)){
        size_collector.collect(*target);
    }
    return state.moveObjectsVector(source_array, d, borders);
}

bool SetProperty::propertyResize(GeometryObject& object, GeometryObject& root){
    bool flag = false;
    const qreal new_value = property_value.toDouble(&flag);
    if(!flag || !std::isfinite(new_value)){
        return false;
    }
    const auto direction= property_name=="width"? Qt::Horizontal: Qt::Vertical;
    qreal new_root_value = new_value;
    if (&root != &object){
        const qreal children_size = prev_value.toDouble();
        if (children_size <= 0 || new_value<Object::minimum_size){
            return false;
        }
        const QRectF current_root_size = root.getSize();
        const qreal current_direction_size= direction == Qt::Horizontal? current_root_size.width(): current_root_size.height();
        new_root_value = current_direction_size * (new_value/children_size);
    }
    if (!canSetSize(root, root.getPropertyResize(new_root_value, direction), borders)){
        return false;
    }
    size_collector.collect(root);
    return property.write(&root, new_root_value);
}

void SetProperty::unexecute(){
    if (property_name=="x" || property_name=="y" || property_name=="width" || property_name=="height"){
        size_collector.unexecute();
    } else if (property_name == "color"){
        for (const auto& prev_color: prev_colors){
            prev_color.object->Object::setColor(prev_color.color);
        }
    } else{
        property.write(object, prev_value);
    }
}
