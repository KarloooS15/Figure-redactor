#include "container.h"
#include "factory.h"
#include "objects.h"
#include <algorithm>
#include <utility>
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

void Container::swapContainer(Container& other_container){
    container.swap(other_container.container);
    const QColor oldDefaultColor = defaultColor;
    defaultColor = other_container.defaultColor;
    other_container.defaultColor = oldDefaultColor;
}

std::unique_ptr<Object> Container::getObject(int index){
    auto it = container.begin() + index;
    std::unique_ptr<Object> object(*it);
    container.erase(it);
    return object;
}

void Container::insertObject(int index, std::unique_ptr<Object> object){
    container.insert(container.begin() + index, object.get());
    object.release();
}

QRectF Container::setRectBorder(QRectF size, const QRectF& borders){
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
    return size;
}

void Container::addObject(Object* object, const QRectF& borders){
    object->setSize(setRectBorder(object->getSize(), borders));
    container.push_back(object);
}

bool Container::setToBorders(const QRectF& borders){
    bool change_flag = false;
    for (Object* object: container){
        const QRectF current_size = object->getSize();
        const QRectF new_size = setRectBorder(current_size, borders);
        if (new_size != current_size){
            object->setSize(new_size);
            change_flag = true;
        }
    }
    return change_flag;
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

bool Container::moveObjects(int d_x, int d_y, const QRectF& borders){
    bool move_flag = false;
    for (Object* obj: container){
        if (obj->getSelect() && obj->move(d_x, d_y, borders)){
            move_flag = true;
        }
    }
    return move_flag;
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

bool Container::saveContainter(const QString& file_name) const{
    QFile file(file_name);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)){
        return false;
    }
    QTextStream stream(&file);
    stream << "Laba_7\n" << container.size() << "\n";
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
    const QString file_title = stream.readLine().trimmed();
    if (file_title != "Laba_7" && file_title != "Laba_6"){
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
