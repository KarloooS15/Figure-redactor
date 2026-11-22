#pragma once
#include <QColor>
#include <QPointF>
#include <QRectF>
#include <QString>
#include <QTextStream>
#include <vector>

class QPainter;
class Factory;

enum class ResizePoint{
    None, North, NorthEast, East, SouthEast, South, SouthWest, West, NorthWest
};

class Object{
protected:
    bool borderCrossed(const QRectF& size, const QRectF& borders) const;
    virtual QRectF getResizedObject(int d_width, int d_height) const;

    QRectF size;
    QColor color;
    bool flag_select = false;
public:
    static constexpr int minimum_size = 5;

    Object(const QRectF& size = {}, const QColor& color = Qt::black);
    virtual ~Object() = default;

    virtual void draw(QPainter& painter) const = 0;
    virtual void collectObjects(std::vector<Object*>& collected_objects);
    virtual QString getType() const = 0;
    virtual void save(QTextStream& stream) const = 0;
    virtual bool load(QTextStream& stream, const Factory& factory) = 0;
    void drawSelect(QPainter& painter) const;
    QRectF getSize() const{
        return size;
    }
    virtual bool contain(const QPointF& point) const{
        return size.contains(point);
    }
    virtual void setSize(const QRectF& new_size){
        size = new_size;
    }
    virtual bool move(int d_width, int d_height, const QRectF& borders);
    virtual bool resize(int d_width, int d_height, const QRectF& borders);
    virtual bool canResize(int d_width, int d_height, const QRectF& borders) const;
    virtual bool pointResize(ResizePoint point, const QPointF& d, const QRectF& borders);
    virtual bool haveConstraint() const{
        return false;
    }

    QColor getColor() const{
        return color;
    }
    virtual void setColor(const QColor& new_color){
        color = new_color;
    }

    bool getSelect() const{
        return flag_select;
    }
    void setSelect(bool select){
        flag_select = select;
    }
};

