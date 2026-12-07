#include "commands/createobject.h"
#include "tools.h"
#include "container.h"
#include "objects.h"
#include "commands/mousemove.h"
#include "commands/mouseresize.h"
#include "commands/setborders.h"
#include "commands/move.h"
#include "commands/resize.h"
#include "commands/select.h"

namespace{
    struct FigureTool{
        Tools current_tool;
        const char* code;
        QString name;
    };

    const FigureTool figure_tools[] = {
    {Tools::Line, "Line", QStringLiteral("Отрезок")},
    {Tools::Ellipse, "Ellipse", QStringLiteral("Эллипс")},
    {Tools::Circle, "Circle", QStringLiteral("Круг")},
    {Tools::Rectangle, "Rectangle", QStringLiteral("Прямоугольник")},
    {Tools::Square, "Square", QStringLiteral("Квадрат")}
    };

    ResizePoint getResizePoint(const QRectF& borders, const QPointF& mouse_point){
        const struct resize_marker{
            QPointF position;
            ResizePoint resize_point;
        } resize_points[] = {
            { {borders.center().x(), borders.top()}, ResizePoint::North},
            { borders.topRight(), ResizePoint::NorthEast},
            { {borders.right(), borders.center().y()}, ResizePoint::East},
            { borders.bottomRight(), ResizePoint::SouthEast},
            { {borders.center().x(), borders.bottom()}, ResizePoint::South},
            { borders.bottomLeft(), ResizePoint::SouthWest},
            { {borders.left(), borders.center().y()}, ResizePoint::West},
            { borders.topLeft(), ResizePoint::NorthWest}
        };
        int radius = 5;
        for (const auto& res_point : resize_points){
            const QRectF circle(res_point.position.x() - radius, res_point.position.y() - radius, 2 * radius, 2 * radius);
            if (circle.contains(mouse_point)){
                return res_point.resize_point;
            }
        }
        return ResizePoint::None;
    }

    const struct key_delta{
        int key;
        QPoint delta;
    } keys[] = {
        {Qt::Key_Left, {-1, 0}},
        {Qt::Key_Right, {1, 0}},
        {Qt::Key_Up, {0, -1}},
        {Qt::Key_Down, {0, 1}},
        {Qt::Key_Escape, {}}
    };
}

std::unique_ptr<Command> createMouseCommand(Container& state, const Factory& factory, Tools current_tool, const QPointF& current_point, Qt::KeyboardModifiers modifiers, const QRectF& borders){
    if (current_tool != Tools::Choose){
        for (const auto& figure: figure_tools){
            if (figure.current_tool == current_tool){
                int size = 100;
                const QRectF figure_borders(current_point.x() - size/2, current_point.y() - size/2, size, size);
                return std::make_unique<CreateObject>(state, factory, QString::fromLatin1(figure.code), figure.name, figure_borders, borders);
            }
        }
        return {};
    }

    const auto& objects = state.getContainer();
    for (auto i = objects.rbegin(); i != objects.rend(); ++i){
        if ((*i)->getSelect()){
            const ResizePoint resize_point = getResizePoint((*i)->getSize(), current_point);
            if (resize_point != ResizePoint::None){
                return std::make_unique<MouseResize>(**i, resize_point, current_point, borders);
            }
        }
    }

    Object* clicked_object = state.getClickedObjects(current_point);
    if (!clicked_object){
        return std::make_unique<Select>(state, Option::DeleteSelection);
    }
    if (modifiers.testFlag(Qt::ControlModifier)){
        return std::make_unique<Select>(state, Option::SetSelection, clicked_object);
    }
    return std::make_unique<MouseMove>(state, *clicked_object, current_point, borders);
}

std::unique_ptr<Command> createKeyCommand(Container& state, int key, Qt::KeyboardModifiers modifiers, const QRectF& borders){
    if (key == Qt::Key_Escape) {
        return std::make_unique<Select>(state, Option::DeleteSelection);
    }

    int step = modifiers.testFlag(Qt::ShiftModifier) ? 10 : 1;

    for (const auto& k : keys) {
        if (k.key == key) {
            const QPoint d = k.delta * step;

            if (modifiers.testFlag(Qt::ControlModifier)) {
                return std::make_unique<Resize>(state, d, borders);
            }

            return std::make_unique<Move>(state, d, borders);
        }
    }
    return {};
}

std::unique_ptr<Command> createSetBordersCommand(Container& state, const QRectF& borders){
    return std::make_unique<SetBorders>(state, borders);
}
