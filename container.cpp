#include "container.h"
#include "movecollector.h"
#include "statebuffer.h"
#include "observer.h"
#include "objects.h"
#include <algorithm>
#include <utility>
#include <QFile>
#include <QSaveFile>
#include <QSet>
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

void Container::subscribe(Observer& observer){
    if (std::find(observers.begin(), observers.end(), &observer) == observers.end()){
        observers.push_back(&observer);
    }
}

void Container::unsubscribe(Observer& observer){
    observers.erase(std::remove(observers.begin(), observers.end(), &observer), observers.end());
}

void Container::notifyObservers(){
    const StateIndex state_index(container);
    for (Object* object : container){
        object->updateFromState(state_index);
    }
    for (Observer* observer : observers){
        observer->stateUpdated(*this);
    }
}

void Container::swapContainer(Container& other_container){
    container.swap(other_container.container);
    selected_nodes.swap(other_container.selected_nodes);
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
    if (!object->getArrowPoints()){
        object->setSize(setRectBorder(object->getSize(), borders));
    }
    container.push_back(object);
}

bool Container::setToBorders(const QRectF& borders){
    bool change_flag = false;
    for (Object* object: container){
        if (object->getArrowPoints()){
            continue;
        }
        const QRectF current_size = object->getSize();
        const QRectF new_size = setRectBorder(current_size, borders);
        if (new_size != current_size){
            object->setSize(new_size);
            change_flag = true;
        }
    }
    return change_flag;
}

Object* Container::getClickedObjects(const QPointF& point, bool include_arrows_flag) const{
    if (include_arrows_flag){
        for (auto i = container.rbegin(); i != container.rend(); ++i){
            if ((*i)->getArrowPoints() && (*i)->contain(point)){
                return *i;
            }
        }
    }
    for (auto i = container.rbegin(); i != container.rend(); ++i){
        if (!(*i)->getArrowPoints() && (*i)->contain(point)){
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

std::vector<Object*> Container::getSelectedNodes() const{
    const QSet<QUuid> index_set(selected_nodes.begin(), selected_nodes.end());
    std::vector<Object*> nodes;
    for (Object* selected_element: getSelectedObjects()){
        if (index_set.isEmpty()){
            nodes.push_back(selected_element);
            continue;
        }
        const auto prev_count = nodes.size();
        std::vector<Object*> childrens;
        selected_element->collectObjects(childrens);
        for (Object* children: childrens){
            if (index_set.contains(children->getId())){
                nodes.push_back(children);
            }
        }
        if (nodes.size() == prev_count){
            nodes.push_back(selected_element);
        }
    }
    return nodes;
}

bool Container::setFocusToRoot(Object& root){
    if (selected_nodes.empty()){
        return false;
    }
    const auto prev_count = selected_nodes.size();
    const StateIndex index_array(container);
    auto current_position = selected_nodes.begin();
    for (const QUuid& id: selected_nodes){
        if (id == root.getId() || index_array.get_root(id) != &root){
            *current_position = id;
            ++current_position;
        }
    }
    selected_nodes.erase(current_position, selected_nodes.end());
    return selected_nodes.size() != prev_count;
}

void Container::useRootSelect(){ 
    selected_nodes.clear(); 
}

std::vector<std::size_t> Container::selectRemovePositions() const{
    const StateIndex index_array(container);
    std::vector<std::size_t> positions;
    for (int i = 0; i < container.size(); ++i){
        const Object* current_object = container[i];
        const ArrowPoints* arrows = current_object->getArrowPoints();
        const Object* start_object = arrows? index_array.get_root(arrows->start): nullptr;
        const Object* end_object = arrows? index_array.get_root(arrows->end): nullptr;
        if (current_object->getSelect() || (start_object && start_object->getSelect()) || (end_object && end_object->getSelect())){
            positions.push_back(i);
        }
    }
    return positions;
}

void Container::replaceSelection(const std::vector<QUuid>& new_selected_index_array){
    const StateIndex index_array(container);
    QSet<Object*> roots;
    selected_nodes.clear();
    for (const QUuid& selected_id: new_selected_index_array){
        if (Object* object = index_array.get_root(selected_id)){
            selected_nodes.push_back(selected_id);
            roots.insert(object);
        }
    }
    for (Object* object: container){
        object->setSelect(roots.contains(object));
    }
}

void Container::setSelection(Object* object){
    setFocusToRoot(*object);
    object->setSelect(!object->getSelect());
}

void Container::selectElement(Object* object){
    useRootSelect();
    for (Object* obj : container){
        if (obj == object){
            obj->setSelect(true);
        } else {
            obj->setSelect(false);
        }
    }
}

void Container::deleteSelection(){
    useRootSelect();
    for (Object* obj: container){
        obj->setSelect(false);
    }
}

void Container::selectAllElements(){
    useRootSelect();
    for (Object* obj: container){
        obj->setSelect(true);
    }
}

bool Container::moveObjects(int d_x, int d_y, const QRectF& borders){
    return moveObjectsVector(getSelectedObjects(), QPointF(d_x, d_y), borders);
}

std::vector<Object*> Container::collectMovedObjects(const std::vector<Object*>& source_objects) const{
    return MoveCollector(container).collect(source_objects);
}

bool Container::moveObjectsVector(const std::vector<Object*>& objects_vector, const QPointF& d, const QRectF& borders){
    if (d.isNull()){
        return false;
    }
    MoveCollector move_collector(container);
    QSet<Object*> accepted_objects;
    for (Object* obj: objects_vector){
        if (accepted_objects.contains(obj)){
            continue;
        }
        const auto moved_objects = move_collector.collect({obj});
        const bool move_flag = std::all_of(moved_objects.begin(), moved_objects.end(), [&](const Object* object){
            return object->canMove(d, borders);
        });
        if (move_flag){
            for (Object* moved_object: moved_objects){
                accepted_objects.insert(moved_object);
            }
        }
    }
    for (Object* accepted_object: accepted_objects){
        accepted_object->move(d.x(), d.y(), borders);
    }
    return !accepted_objects.isEmpty();
}

void Container::resizeObjects(int d_width, int d_height, const QRectF& borders){
    for (Object* obj: container){
        if (obj->getSelect() && !obj->getArrowPoints()){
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
    QSaveFile file(file_name);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)){
        return false;
    }
    QTextStream stream(&file);
    StateBuffer::write(stream, container);
    stream.flush();
    return stream.status() == QTextStream::Ok && file.commit();
}

bool Container::loadContainer(const QString& file_name, const Factory& factory){
    QFile file(file_name);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)){
        return false;
    }
    QTextStream stream(&file);
    std::vector<std::unique_ptr<Object>> loaded_objects;
    if (!StateBuffer::read(stream, factory, loaded_objects)){
        return false;
    }

    Container replaced_container;
    replaced_container.setDefaultColor(getDefaultColor());
    for (auto& object: loaded_objects){
        replaced_container.insertObject(replaced_container.container.size(), std::move(object));
    }
    const StateIndex index_array(replaced_container.container);
    for (const Object* object: replaced_container.container){
        if (const auto* arrows = object->getArrowPoints()){
            const Object* start = index_array.find(arrows->start);
            const Object* end = index_array.find(arrows->end);
            if (!start || !end || start->getArrowPoints() || end->getArrowPoints()){
                return false;
            }
        }
    }
    swapContainer(replaced_container);
    return true;
}
