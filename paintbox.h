#pragma once
#include <QWidget>
#include <QColor>
#include <QPointF>
#include <QRectF>
#include "objects.h"

class Container;

enum class Tool{
    Choose,
    Line,
    Ellipse,
    Circle,
    Rectangle,
    Square
};

class PaintBox: public QWidget{
    Q_OBJECT
private:
    enum class MouseActions{
        None, Move, Resize
    };
    Object* createObject(Tool tool, const QPointF& center, const QColor& color) const;
    ResizePoint getResizedPoint(const Object* object, const QPointF& point) const;
    Container* storage;
    Tool tool = Tool::Choose;
    MouseActions mouse_action = MouseActions::None;
    Object* active_object = nullptr;
    ResizePoint active_point = ResizePoint::None;
    QPointF mouse_position;
protected:
    void paintEvent(QPaintEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
    void keyPressEvent(QKeyEvent* event) override;
    void resizeEvent(QResizeEvent* event) override;
public:
    explicit PaintBox(Container* storage, QWidget* parent = nullptr);

    void setTool(Tool new_tool);
    Tool getTool() const{
        return tool;
    }

    QRectF getBorders() const;
};

