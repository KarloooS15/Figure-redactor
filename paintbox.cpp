#include "paintbox.h"
#include "container.h"
#include "figures.h"
#include <QKeyEvent>
#include <QMouseEvent>
#include <QPainter>
#include <QPalette>
#include <QPen>

PaintBox::PaintBox(Container* storage, QWidget* parent):
    QWidget(parent), storage(storage){
    setFocusPolicy(Qt::StrongFocus);
    setMinimumSize(900, 500);
    setAutoFillBackground(true);
    QPalette p = palette();
    p.setColor(QPalette::Window, Qt::white);
    setPalette(p);
}

void PaintBox::setTool(Tool new_tool){
    tool = new_tool;
}

QRectF PaintBox::getBorders() const{
    return QRectF(rect());
}

ResizePoint PaintBox::getResizedPoint(const Object* object, const QPointF& point) const{
    const QRectF size_object = object->getSize();
    const QPointF positions[] = {
        QPointF(size_object.center().x(), size_object.top()),
        size_object.topRight(),
        QPointF(size_object.right(), size_object.center().y()),
        size_object.bottomRight(),
        QPointF(size_object.center().x(), size_object.bottom()),
        size_object.bottomLeft(),
        QPointF(size_object.left(), size_object.center().y()),
        size_object.topLeft()
    };

    const ResizePoint points[] = {
        ResizePoint::North,
        ResizePoint::NorthEast,
        ResizePoint::East,
        ResizePoint::SouthEast,
        ResizePoint::South,
        ResizePoint::SouthWest,
        ResizePoint::West,
        ResizePoint::NorthWest
    };

    qreal radius = 5;
    for (int i=0; i<8; ++i){
        if (QRectF(positions[i].x() - radius, positions[i].y() - radius, 2*radius, 2*radius).contains(point)){
            return points[i];
        }
    }
    return ResizePoint::None;
}

Object* PaintBox::createObject(Tool tool, const QPointF& center, const QColor& color) const{
    switch (tool) {
    case Tool::Line:
        return new Line(QRectF(center.x() - 50, center.y() - 25, 100, 50), color);
    case Tool::Ellipse:
        return new Ellipse(QRectF(center.x() - 50, center.y() - 25, 100, 50), color);
    case Tool::Circle:
        return new Circle(QRectF(center.x() - 50, center.y() - 50, 100, 100), color);
    case Tool::Rectangle:
        return new Rectangle(QRectF(center.x() - 50, center.y() - 25, 100, 50), color);
    case Tool::Square:
        return new Square(QRectF(center.x() - 50, center.y() - 50, 100, 100), color);
    case Tool::Choose:
        break;
    }
    return nullptr;
}

void PaintBox::paintEvent(QPaintEvent*){
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    for (Object* obj: storage->getContainer()){
        obj->draw(painter);
        obj->drawSelect(painter);
    }
    painter.setPen(QPen(QColor()));
    painter.setBrush(Qt::NoBrush);
    painter.drawRect(rect().adjusted(0, 0, -1, -1));
}

void PaintBox::mousePressEvent(QMouseEvent* event){
    if (event->button() != Qt::LeftButton){
        return;
    }
    setFocus();
    const QPointF point = event->localPos();

    mouse_action = MouseActions::None;
    active_object = nullptr;
    active_point = ResizePoint::None;

    if (tool != Tool::Choose){
        Object* new_object = createObject(tool, point, storage->getDefaultColor());
        if (new_object){
            storage->addObject(std::move(new_object), getBorders());
            storage->selectElement(new_object);
        }
    } else{
        const auto& objects = storage->getContainer();
        for (auto i=objects.rbegin(); i!=objects.rend(); ++i){
            if ((*i)->getSelect()){
                const ResizePoint resize_point = getResizedPoint(*i, point);
                if (resize_point != ResizePoint::None){
                    active_object = *i;
                    active_point = resize_point;
                    mouse_action = MouseActions::Resize;
                    mouse_position = point;
                    update();
                    return;
                }
            }
        }

        Object* click_objects = storage->getClickedObjects(point);
        if (!click_objects){
            storage->deleteSelection();
        } else if (event->modifiers() & Qt::ControlModifier){
            storage->setSelection(click_objects);
        } else {
            if (!click_objects->getSelect()){
                storage->selectElement(click_objects);
            }
            mouse_action = MouseActions::Move;
            mouse_position = point;
        }
    }
    update();
}

void PaintBox::mouseMoveEvent(QMouseEvent* event){
    if (!(event->buttons() & Qt::LeftButton) || mouse_action == MouseActions::None){
        QWidget::mouseMoveEvent(event);
        return;
    }

    const QPointF point = event->localPos();
    const QPointF d = point - mouse_position;
    if (mouse_action == MouseActions::Move){
        const int d_x = d.x();
        const int d_y = d.y();
        if (d_x != 0 || d_y != 0){
            storage->moveObjects(d_x, d_y, getBorders());
            mouse_position = point;
            update();
        }
    } else if (mouse_action == MouseActions::Resize && active_object){
        if (active_object->pointResize(active_point, d, getBorders())){
            mouse_position = point;
            update();
        }
    }
}

void PaintBox::mouseReleaseEvent(QMouseEvent* event){
    if (event->button() == Qt::LeftButton){
        mouse_action = MouseActions::None;
        active_object = nullptr;
        active_point = ResizePoint::None;
    }
    QWidget::mouseReleaseEvent(event);
}

void PaintBox::keyPressEvent(QKeyEvent* event){
    int key = event->key();
    auto modifier = event->modifiers();
    int step = (modifier & Qt::ShiftModifier) ? 10 : 1;

    if (key == Qt::Key_Escape){
        storage->deleteSelection();
        update();
        return;
    }

    int d_x = 0;
    int d_y = 0;
    switch(key){
    case Qt::Key_Left:
        d_x = -step;
        break;
    case Qt::Key_Right:
        d_x = step;
        break;
    case Qt::Key_Up:
        d_y = -step;
        break;
    case Qt::Key_Down:
        d_y = step;
        break;
    default:
        QWidget::keyPressEvent(event);
        return;
    }

    if (modifier & Qt::ControlModifier){
        storage->resizeObjects(d_x, d_y, getBorders());
    } else {
        storage->moveObjects(d_x, d_y, getBorders());
    }

    update();
}

void PaintBox::resizeEvent(QResizeEvent* event){
    QWidget::resizeEvent(event);
    storage->SetAllBorders(getBorders());
    update();
}
