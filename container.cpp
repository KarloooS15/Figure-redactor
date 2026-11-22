#include "container.h"
#include "figures.h"
#include "factory.h"
#include "group.h"
#include <algorithm>
#include <QFile>
#include <QTextStream>
#include <QIODevice>

using namespace std;

Container::Container():
    defaultColor()
{}

Container::~Container(){
    for (Object* object: container){
        delete object;
    }
}

static void setRectBorders(QRectF& size, const QRectF& borders){
    double k = 1.0;
    if (size.width() > borders.width()){
        k = std::min(k, borders.width()/size.width());
    }
    if (size.height() > borders.height()){
        k = std::min(k, borders.height()/size.height());
    }
    size.setSize(QSizeF(size.width() * k, size.height() * k));

    qreal new_x = std::max(borders.left(), std::min(size.x(), borders.right() - size.width()));
    qreal new_y = std::max(borders.top(), std::min(size.y(), borders.bottom() - size.height()));
    size.moveTopLeft(QPointF(new_x, new_y));
}

void Container::addObject(Object* object, const QRectF& borders){
    QRectF size = object->getSize();
    setRectBorders(size, borders);
    object->setSize(size);
    container.push_back(std::move(object));
}

void Container::SetAllBorders(const QRectF& borders){
    for (Object* obj: container){
        QRectF size = obj->getSize();
        setRectBorders(size, borders);
        obj->setSize(size);
    }
}

Object* Container::getClickedObjects(const QPointF& point) const{
    for (auto i = container.rbegin(); i != container.rend(); ++i){
        if ((*i)->contain(point)){
            return *i;
        }
    }
    return nullptr;
}

vector<Object*> Container::getSelectedObjects() const{
    vector<Object*> selected_objects;
    for (const auto& object: container){
        if (object->getSelect()){
            selected_objects.push_back(object);
        }
    }
    return selected_objects;
}

void Container::setSelection(Object* object){
    object->setSelect(!object->getSelect());
}

void Container::selectElement(Object* object){
    for (Object* obj : container){
        if (obj == object){
            obj->setSelect(true);
        } else {
            obj->setSelect(false);
        }
    }
}

void Container::deleteSelection(){
    for (Object* obj: container){
        obj->setSelect(false);
    }
}

void Container::selectAllElements(){
    for (Object* obj: container){
        obj->setSelect(true);
    }
}

void Container::deleteObjects(){
    for (auto i = container.begin(); i != container.end();){
        if ((*i)->getSelect()){
            delete *i;
            i = container.erase(i);
        } else {
            ++i;
        }
    }
}

void Container::moveObjects(int d_x, int d_y, const QRectF& borders){
    for (Object* obj: container){
        if (obj->getSelect()){
            obj->move(d_x, d_y, borders);
        }
    }
}

void Container::resizeObjects(int d_width, int d_height, const QRectF& borders){
    for (Object* obj: container){
        if (obj->getSelect()){
            obj->resize(d_width, d_height, borders);
        }
    }
}

void Container::setSelectColor(const QColor& select_color){
    for (Object* obj: container){
        if (obj->getSelect()){
            obj->setColor(select_color);
        }
    }
}

bool Container::makeGroup(){
    int selected_cnt = 0;
    for (Object* object: container){
        if (object->getSelect()){
            ++selected_cnt;
        }
    }
    if (selected_cnt < 2){
        return false;
    }
    auto* new_group = new Group();
    std::vector<Object*> not_selected_objects;
    not_selected_objects.reserve(container.size() - selected_cnt);
    for (Object* object: container){
        if (object->getSelect()){
            new_group->addObject(object);
        } else {
            not_selected_objects.push_back(object);
        }
    }
    container = std::move(not_selected_objects);
    new_group->setSelect(true);
    container.push_back(new_group);
    return true;
}

bool Container::deleteSelectedGroups(){
    for (auto i = container.begin(); i != container.end();){
        auto* group = dynamic_cast<Group*>(*i);
        if (!group || !group->getSelect()){
            ++i;
            continue;
        }
        std::vector<Object*> deleted_group = group->releaseObjects();
        i = container.erase(i);
        delete group;
        for (Object* object: deleted_group){
            object->setSelect(true);
            i = container.insert(i, object);
            ++i;
        }
    }
    return true;
}

bool Container::saveContainter(const QString& file_name) const{
    QFile file(file_name);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)){
        return false;
    }
    QTextStream stream(&file);
    stream << "Laba_6\n" << container.size() << "\n";
    for (const Object* object: container){
        object->save(stream);
    }
    stream.flush();
    if (stream.status() != QTextStream::Ok){
        return false;
    }
    return true;
}

bool Container::loadContainer(const QString& file_name, const Factory& factory){
    QFile file(file_name);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)){
        return false;
    }
    QTextStream stream(&file);
    if (stream.readLine().trimmed() != "Laba_6"){
        return false;
    }
    bool flag = false;
    const int container_size = stream.readLine().trimmed().toInt(&flag);
    if (!flag || container_size < 0 || container_size > 1000){
        return false;
    }
    std::vector<Object*> load_container;
    load_container.reserve(static_cast<size_t>(container_size));
    for (int i=0; i<container_size; ++i){
        Object* object = factory.readObject(stream);
        if (!object){
            for (Object* element: load_container){
                delete element;
            }
            return false;
        }
        load_container.push_back(object);
    }
    for (Object* object: container){
        delete object;
    }
    container = std::move(load_container);
    return true;
}
