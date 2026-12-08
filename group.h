#pragma once
#include "geometryobject.h"
#include <vector>

class Factory;

class Group: public GeometryObject{
private:
    std::vector<Object*> objects;
    void updateBorders();
public:
    Group();
    Group(const Group&) = delete;
    Group& operator=(const Group&) = delete;
    ~Group() override;
    QString getType() const override{
        return "Group";
    }
    QString getName() const override{ 
        return QStringLiteral("Группа"); 
    }
    QColor getColor() const override;
    void draw(QPainter& painter) const override;

    void save(QTextStream& stream) const override;
    bool load(QTextStream& stream, const Factory& factory) override;

    bool resize(int d_width, int d_height, const QRectF& borders) override;
    bool canResize(int d_width, int d_height, const QRectF& borders) const override;

    void setSize(const QRectF& new_size) override;
    void setColor(const QColor& new_color) override;
    void addObject(Object* object);
    std::vector<Object*> releaseObjects();
    const std::vector<Object*>& getChildrens() const{
        return objects;
    }
};