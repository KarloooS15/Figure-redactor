#include "group.h"
#include "factory.h"
#include <QColor>
#include <QTextStream>
#include <QString>

Group::Group():
    GeometryObject({}, Qt::black)
{}

Group::~Group(){
    for (Object* object: objects){
        delete object;
    }
}

void Group::updateBorders(){
    if (objects.empty()){
        size = {};
        return;
    }
    QRectF borders = objects.front()->getSize();
    for (size_t i=1; i<objects.size(); ++i){
        borders = borders.united(objects[i]->getSize());
    }
    size = borders;
}

void Group::draw(QPainter& painter) const{
    for (const Object* object: objects){
        object->draw(painter);
    }
}

QColor Group::getColor() const{
    if (objects.empty()){
        return color;
    }
    const QColor first_color = objects.front()->getColor();
    for (const Object* object : objects){
        if (object->getColor() != first_color){
            return {};
        }
    }
    return first_color;
}

void Group::setColor(const QColor& new_color){
    color = new_color;
    for (Object* object: objects){
        object->setColor(new_color);
    }
}

bool Group::resize(int d_width, int d_height, const QRectF& borders){
    if (!canResize(d_width, d_height, borders)){
        return false;
    }
    for (Object* object: objects){
        object->resize(d_width, d_height, borders);
    }
    updateBorders();
    return true;
}

bool Group::canResize(int d_width, int d_height, const QRectF& borders) const{
    if (!Object::canResize(d_width, d_height, borders)){
        return false;
    }
    for (const Object* object: objects){
        if (!object->canResize(d_width, d_height, borders)){
            return false;
        }
    }
    return true;
}

void Group::setSize(const QRectF& new_size){
    if (objects.empty()){
        size = new_size;
        return;
    }

    const QRectF old_size = size;
    const qreal k_x = old_size.width() > 0? new_size.width() / old_size.width(): 1;
    const qreal k_y = old_size.height() > 0? new_size.height() / old_size.height(): 1;
    for (Object* object: objects){
        const QRectF object_size = object->getSize();
        const QRectF new_object_size(new_size.left() + (object_size.left()-old_size.left()) * k_x,
                                     new_size.top() + (object_size.top() - old_size.top()) * k_y,
                                     object_size.width() * k_x, object_size.height() * k_y);
        object->setSize(new_object_size);
    }
    updateBorders();
}

void Group::addObject(Object* object){
    if (!object || object == this){
        return;
    }
    objects.push_back(object);
    updateBorders();
}

std::vector<Object*> Group::releaseObjects(){
    auto release_objects = std::move(objects);
    objects.clear();
    updateBorders();
    return release_objects;
}

void Group::save(QTextStream& stream) const{
    saveCode(stream);
    stream << objects.size() << '\n';
    for (const Object* object: objects){
        object->save(stream);
    }
}

bool Group::load(QTextStream &stream, const Factory& factory){
    bool flag = false;
    int count = stream.readLine().trimmed().toInt(&flag);
    if (!flag || count < 0 || count > 1000){
        return false;
    }
    std::vector<Object*> load_objects;
    load_objects.reserve(static_cast<size_t>(count));
    for (int i=0; i<count; ++i){
        Object* object = factory.readObject(stream);
        if (!object || object->getArrowPoints()){
            delete object;
            for (Object* element: load_objects){
                delete element;
            }
            return false;
        }
        load_objects.push_back(object);
    }

    for (Object* object: objects){
        delete object;
    }
    objects = std::move(load_objects);
    updateBorders();
    return true;
}
