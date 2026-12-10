#pragma once
#include "geometryobject.h"
#include "factory.h"

class ObjectFactory: public Factory{
public:
    Object* createObject(const QString& code) const override;
};

class Rectangle: public GeometryObject{
public:
    using GeometryObject::GeometryObject;

    void draw(QPainter& painter) const override;
    QString getType() const override{
        return "Rectangle";
    }
    QString getName() const override{ 
        return QStringLiteral("Прямоугольник"); 
    }

    void save(QTextStream& stream) const override;
    bool load(QTextStream& stream, const Factory& factory) override;
};

class Square: public Rectangle{
protected:
    QRectF getResizedObject(int d_width, int d_height) const override;
public:
    using Rectangle::Rectangle;

    QString getType() const override{
        return "Square";
    }
    QString getName() const override{ 
        return QStringLiteral("Квадрат"); 
    }

    bool haveConstraint() const override{
        return true;
    }
};

class Ellipse: public GeometryObject{
public:
    using GeometryObject::GeometryObject;

    void draw(QPainter& painter) const override;
    QString getType() const override{
        return "Ellipse";
    }
    QString getName() const override{ 
        return QStringLiteral("Эллипс"); 
    }

    void save(QTextStream& stream) const override;
    bool load(QTextStream& stream, const Factory& factory) override;
};

class Circle: public Ellipse{
protected:
    QRectF getResizedObject(int d_width, int d_height) const override;
public:
    using Ellipse::Ellipse;

    QString getType() const override{
        return "Circle";
    }
    QString getName() const override{ 
        return QStringLiteral("Круг"); 
    }

    bool haveConstraint() const override{
        return true;
    }
};

class Line: public GeometryObject{
public:
    using GeometryObject::GeometryObject;

    void draw(QPainter& painter) const override;
    bool contain(const QPointF& point) const override;
    QString getType() const override{
        return "Line";
    }
    QString getName() const override{ 
        return QStringLiteral("Отрезок"); 
    }

    void save(QTextStream& stream) const override;
    bool load(QTextStream& stream, const Factory& factory) override;
};
