#include "figures.h"
#include "group.h"
#include "arrow.h"

#include <QBrush>
#include <QPainter>
#include <QPainterPath>
#include <QPainterPathStroker>
#include <QPen>
#include <cmath>

Object* ObjectFactory::createObject(const QString& code) const{
    if (code == "Rectangle"){
        return new Rectangle;
    }
    if (code == "Square"){
        return new Square;
    }
    if (code == "Ellipse"){
        return new Ellipse;
    }
    if (code == "Circle"){
        return new Circle;
    }
    if (code == "Line"){
        return new Line;
    }
    if (code == "Group"){
        return new Group;
    }
    if (code == "Arrow"){
        return new Arrow;
    }
    return nullptr;
}

static void saveSize(QTextStream& stream, const Object& object){
    const QRectF rect = object.getSize();
    const QColor color = object.getColor();
    stream << rect.x() << " " << rect.y() << " " << rect.width() << " " << rect.height() << " " << color.red() << " " << color.green() << " " << color.blue() << " " << color.alpha() << '\n';
}

static bool loadSize(QTextStream& stream, Object& object){
    double x, y, width, height;
    int red, green, blue, alpha;
    stream >> x >> y >> width >> height >> red >> green >> blue >> alpha;
    stream.readLine();
    if (stream.status() != QTextStream::Ok || !std::isfinite(x) || !std::isfinite(y)
    || !std::isfinite(width) || !std::isfinite(height)
    || width < 0 || height < 0 || red < 0 || red > 255 || green < 0 || green > 255 || blue < 0 || blue > 255 || alpha < 0 || alpha > 255){
        return false;
    }
    object.setSize(QRectF(x, y, width, height));
    object.setColor(QColor(red, green, blue, alpha));
    return true;
}


void Rectangle::save(QTextStream& stream) const{
    saveCode(stream);
    saveSize(stream, *this);
}

bool Rectangle::load(QTextStream& stream, const Factory&){
    return loadSize(stream, *this);
}

void Rectangle::draw(QPainter& painter) const{
    painter.setPen(QPen(color.darker(150), 1));
    painter.setBrush(QBrush(color));
    painter.drawRect(size);
}

QRectF Square::getResizedObject(int d_width, int d_height) const {
    int d = (d_width != 0)? d_width: d_height;
    int new_size = size.width() + d;
    return QRectF(size.x(), size.y(), new_size, new_size);
}

void Ellipse::save(QTextStream& stream) const{
    saveCode(stream);
    saveSize(stream, *this);
}

bool Ellipse::load(QTextStream& stream, const Factory&){
    return loadSize(stream, *this);
}

void Ellipse::draw(QPainter& painter) const{
    painter.setPen(QPen(color.darker(150), 1));
    painter.setBrush(QBrush(color));
    painter.drawEllipse(size);
}

QRectF Circle::getResizedObject(int d_width, int d_height) const {
    int d = (d_width != 0)? d_width: d_height;
    int new_size = size.width() + d;
    return QRectF(size.x(), size.y(), new_size, new_size);
}

void Line::draw(QPainter& painter) const{
    painter.setPen(QPen(color, 2));
    painter.drawLine(size.topLeft(), size.bottomRight());
}

bool Line::contain(const QPointF& point) const{
    QPainterPath line_up;
    line_up.moveTo(size.topLeft());
    line_up.lineTo(size.bottomRight());
    QPainterPathStroker stroker;
    stroker.setWidth(10);
    return stroker.createStroke(line_up).contains(point);
}

void Line::save(QTextStream& stream) const{
    saveCode(stream);
    saveSize(stream, *this);
}

bool Line::load(QTextStream& stream, const Factory&){
    return loadSize(stream, *this);
}
