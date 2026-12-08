#include "objects.h"
#include <QPainter>
#include <QPen>
#include <QBrush>

Object::Object(const QRectF& size, const QColor& color):
    size(size), color(color)
{}

void Object::saveCode(QTextStream& stream) const{
    stream << getType() << ' ' << getId().toString(QUuid::WithoutBraces) << '\n';
}

const std::vector<Object*>& Object::getChildrens() const{
    static const std::vector<Object*> childrens;
    return childrens;
}

void Object::collectObjects(std::vector<Object*>& collected_objects){
    collected_objects.push_back(this);
    for (Object* children : getChildrens()){
        children->collectObjects(collected_objects);
    }
}

void Object::drawSelect(QPainter& painter) const{
    if (!flag_select){
        return;
    }

    painter.save();
    painter.setPen(QPen(select_color, 5 , Qt::SolidLine));
    painter.setBrush(Qt::NoBrush);
    painter.drawRect(size.adjusted(-2, -2, 2, 2));
    painter.setPen(QPen(QColor(45, 90, 180), 1));
    painter.setBrush(Qt::white);
    const QPointF points[] = {
        QPointF(size.center().x(), size.top()),
        size.topRight(),
        QPointF(size.right(), size.center().y()),
        size.bottomRight(),
        QPointF(size.center().x(), size.bottom()),
        size.bottomLeft(),
        QPointF(size.left(), size.center().y()),
        size.topLeft()
    };
    for (const QPointF& point: points){
        painter.drawRect(QRectF(point.x()-3, point.y()-3, 6, 6));
    }

    painter.restore();
}

bool Object::borderCrossed(const QRectF& size, const QRectF& borders) const{
    return (!borders.contains(size));
}

bool Object::canMove(const QPointF& d, const QRectF& borders) const{
    const QRectF new_size = size.translated(d);
    return !getArrowPoints() && new_size.left() >= borders.left() && new_size.top() >= borders.top()
        && new_size.right() <= borders.right() && new_size.bottom() <= borders.bottom();
}

bool Object::move(int d_width, int d_height, const QRectF& borders){
    if (!canMove(QPointF(d_width, d_height), borders)){
        return false;
    }
    setSize(size.translated(d_width, d_height));
    return true;
}

QRectF Object::getResizedObject(int d_width, int d_height) const{
    return QRectF(size.x(), size.y(), size.width() + d_width, size.height() + d_height);
}

bool Object::resize(int d_width, int d_height, const QRectF& borders){
    if (!canResize(d_width, d_height, borders)){
        return false;
    }
    size = getResizedObject(d_width, d_height);
    return true;
}

bool Object::canResize(int d_width, int d_height, const QRectF& borders) const{
    const QRectF new_size = getResizedObject(d_width, d_height);
    return new_size.width() >= minimum_size && new_size.height() >= minimum_size && !borderCrossed(new_size, borders);
}

bool Object::pointResize(ResizePoint point, const QPointF& d, const QRectF& borders){
    if (point == ResizePoint::None){
        return false;
    }

    QRectF new_size = size;
    bool north_flag = (point == ResizePoint::NorthWest || point == ResizePoint::North || point == ResizePoint::NorthEast);
    bool east_flag = (point == ResizePoint::NorthEast || point == ResizePoint::East || point == ResizePoint::SouthEast);
    bool south_flag = (point == ResizePoint::SouthEast || point == ResizePoint::South || point == ResizePoint::SouthWest);
    bool west_flag = (point == ResizePoint::SouthWest || point == ResizePoint::West || point == ResizePoint::NorthWest);

    if (north_flag){
        new_size.setTop(new_size.top() + d.y());
    }
    if (east_flag){
        new_size.setRight(new_size.right() + d.x());
    }
    if (south_flag){
        new_size.setBottom(new_size.bottom() + d.y());
    }
    if (west_flag){
        new_size.setLeft(new_size.left() + d.x());
    }

    if (haveConstraint()){
        const QRectF old_size = size;
        qreal new_width = new_size.width();
        qreal new_height = new_size.height();
        bool constraint_flag = (north_flag || south_flag) && (west_flag || east_flag);
        if (constraint_flag){
            const qreal new_d = qAbs(d.x()) >= qAbs(d.y()) ? new_width : new_height;
            new_width = new_d;
            new_height = new_d;
        } else if (west_flag || east_flag){
            new_height = new_width;
        } else {
            new_width = new_height;
        }

        if (north_flag){
            new_size.setTop(old_size.bottom() - new_height);
        } else if (south_flag){
            new_size.setBottom(old_size.top() + new_height);
        } else new_size.setHeight(new_height);

        if (east_flag){
            new_size.setRight(old_size.left() + new_width);
        } else if (west_flag){
            new_size.setLeft(old_size.right() - new_width);
        } else new_size.setWidth(new_width);

        if (!north_flag && !south_flag){
            new_size.moveCenter(QPointF(new_size.center().x(), old_size.center().y()));
        }
        if (!east_flag && !west_flag){
            new_size.moveCenter(QPointF(old_size.center().x(), new_size.center().y()));
        }
    }

    if (new_size.width() < minimum_size || new_size.height() < minimum_size || borderCrossed(new_size, borders)){
        return false;
    }
    setSize(new_size);
    return true;
}
