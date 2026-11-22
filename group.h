#pragma once
#include "objects.h"
#include <vector>

class Factory;

class Group: public Object{
private:
    std::vector<Object*> objects;
    void updateBorders();
public:
    Group();
    Group(const Group&) = delete;
    Group& operator=(const Group&) = delete;
    ~Group() override;
    void collectObjects(std::vector<Object*>& collected_objects) override;
    QString getType() const override{
        return "Group";
    }
    void draw(QPainter& painter) const override;

    void save(QTextStream& stream) const override;
    bool load(QTextStream& stream, const Factory& factory) override;

    bool move(int d_x, int d_y, const QRectF& borders) override;
    bool resize(int d_width, int d_height, const QRectF& borders) override;
    bool canResize(int d_width, int d_height, const QRectF& borders) const override;

    void setSize(const QRectF& new_size) override;
    void setColor(const QColor& new_color) override;
    void addObject(Object* object);
    std::vector<Object*> releaseObjects();
    const std::vector<Object*>& getObjects() const{
        return objects;
    }
};