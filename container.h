#pragma once
#include <QColor>
#include <QPointF>
#include <QRectF>
#include <QString>
#include <QUuid>
#include <vector>
#include <memory>

using namespace std;

class Object;
class Factory;
class Observer;

class Container{
private:
    vector<Object*> container;
    QColor defaultColor;
    vector<Observer*> observers;
    vector<QUuid> selected_nodes;
    static QRectF setRectBorder(QRectF size, const QRectF& borders);
public:
    Container();
    Container(const Container&) = delete;
    Container& operator=(const Container&) = delete;
    ~Container();

    void subscribe(Observer& observer);
    void unsubscribe(Observer& observer);
    void notifyObservers();

    void swapContainer(Container& other_container);
    std::unique_ptr<Object> getObject(int index);
    void insertObject(int index, std::unique_ptr<Object> object);

    void addObject(Object* object, const QRectF& borders);
    bool setToBorders(const QRectF& borders);
    Object* getClickedObjects(const QPointF& point, bool include_arrows_flag = true) const;
    vector<Object*> getSelectedObjects() const;
    vector<Object*> getSelectedNodes() const;
    bool setFocusToRoot(Object& root);
    void useRootSelect();

    std::vector<std::size_t> selectRemovePositions() const;
    void replaceSelection(const std::vector<QUuid>& id_array);
    void setSelection(Object* object);
    void selectElement(Object* object);
    void deleteSelection();
    void selectAllElements();

    bool moveObjects(int d_x, int d_y, const QRectF& borders);
    bool moveObjectsVector(const std::vector<Object*>& objects_vector, const QPointF& d, const QRectF& borders);
    std::vector<Object*> collectMovedObjects(const std::vector<Object*>& source_objects) const;
    void resizeObjects(int d_width, int d_height, const QRectF& borders);
    void setSelectColor(const QColor& select_color);
    
    bool saveContainter(const QString& file_name) const;
    bool loadContainer(const QString& file_name, const Factory& factory);

    const vector<Object*>& getContainer() const{
        return container;
    }
    QColor getDefaultColor() const{
        return defaultColor;
    }
    void setDefaultColor(const QColor& new_color){
        defaultColor = new_color;
    }
};

