#pragma once
#include "objects.h"
#include "factory.h"

class ObjectFactory: public Factory{
public:
    Object* createObject(const QString& code) const override;
};

class Rectangle: public Object{
public:
    using Object::Object;

    void draw(QPainter& painter) const override;
    QString getType() const override{
        return "Rectangle";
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

    bool haveConstraint() const override{
        return true;
    }
};

class Ellipse: public Object{
public:
    using Object::Object;

    void draw(QPainter& painter) const override;
    QString getType() const override{
        return "Ellipse";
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

    bool haveConstraint() const override{
        return true;
    }
};

class Line: public Object{
public:
    using Object::Object;

    void draw(QPainter& painter) const override;
    bool contain(const QPointF& point) const override;
    QString getType() const override{
        return "Line";
    }

    void save(QTextStream& stream) const override;
    bool load(QTextStream& stream, const Factory& factory) override;
};

