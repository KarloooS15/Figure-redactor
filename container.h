#pragma once
#include <QColor>
#include <QPointF>
#include <QRectF>
#include <QString>
#include <vector>
#include <memory>

using namespace std;

class Object;
class Factory;

class Container{
private:
    vector<Object*> container;
    QColor defaultColor;
    static QRectF setRectBorder(QRectF size, const QRectF& borders);
public:
    Container();
    Container(const Container&) = delete;
    Container& operator=(const Container&) = delete;
    ~Container();

    void swapContainer(Container& other_container);
    std::unique_ptr<Object> getObject(int index);
    void insertObject(int index, std::unique_ptr<Object> object);

    void addObject(Object* object, const QRectF& borders);
    bool setToBorders(const QRectF& borders);
    Object* getClickedObjects(const QPointF& point) const;
    vector<Object*> getSelectedObjects() const;

    void setSelection(Object* object);
    void selectElement(Object* object);
    void deleteSelection();
    void selectAllElements();

    bool moveObjects(int d_x, int d_y, const QRectF& borders);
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

