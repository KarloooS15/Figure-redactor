#pragma once
#include "objects.h"

class GeometryObject: public Object{
    Q_OBJECT
    Q_PROPERTY(qreal x READ get_x WRITE set_x)
    Q_PROPERTY(qreal y READ get_y WRITE set_y)
    Q_PROPERTY(qreal width READ getWidth WRITE setWidth)
    Q_PROPERTY(qreal height READ getHeight WRITE setHeight)
    Q_CLASSINFO("x", "X")
    Q_CLASSINFO("y", "Y")
    Q_CLASSINFO("width", "Ширина")
    Q_CLASSINFO("height", "Высота")

private:
    qreal get_x() const{ 
        return size.x(); 
    }
    qreal get_y() const{ 
        return size.y(); 
    }
    qreal getWidth() const{ 
        return size.width(); 
    }
    qreal getHeight() const{ 
        return size.height(); 
    }

    void set_x(qreal new_x){ 
        setSize(size.translated(new_x - get_x(), 0)); 
    }
    void set_y(qreal new_y){ 
        setSize(size.translated(0, new_y - get_y())); 
    }
    void setWidth(qreal new_width){ 
        setSize(getPropertyResize(new_width, Qt::Horizontal)); 
    }
    void setHeight(qreal new_height){ 
        setSize(getPropertyResize(new_height, Qt::Vertical)); 
    }

public:
    using Object::Object;

    QRectF getPropertyResize(qreal new_value, Qt::Orientation dimension) const;
};
