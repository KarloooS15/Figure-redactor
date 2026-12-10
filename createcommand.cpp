#include "createcommand.h"
#include "tools.h"
#include "container.h"
#include "objects.h"
#include "stateindex.h"
#include "commands/createarrow.h"
#include "commands/createobject.h"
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

    using KeyCommand = std::unique_ptr<Command>(*)(Container&, const QPoint&, const QRectF&);
    template<class T>
    std::unique_ptr<Command> arrowCommand(Container& state, const QPoint& d, const QRectF& borders){
        return std::make_unique<T>(state, d, borders);
    }

    std::unique_ptr<Command> clearSelectionCommand(Container& state, const QPoint&, const QRectF&){
        return std::make_unique<Select>(state, Option::DeleteSelection);
    }

    const struct key_delta{
        int key;
        QPoint direction;
        KeyCommand normal_key;
        KeyCommand control_key;
    } keys[] = {
        {Qt::Key_Left, {-1, 0}, arrowCommand<Move>, arrowCommand<Resize>},
        {Qt::Key_Right, {1, 0}, arrowCommand<Move>, arrowCommand<Resize>},
        {Qt::Key_Up, {0, -1}, arrowCommand<Move>, arrowCommand<Resize>},
        {Qt::Key_Down, {0, 1}, arrowCommand<Move>, arrowCommand<Resize>},
        {Qt::Key_Escape, {}, clearSelectionCommand, clearSelectionCommand}
    };
}

bool isArrowTool(Tools current_tool){
    return current_tool == Tools::Arrow || current_tool == Tools::BidirectionArrow;
}

bool clearArrowStart(const Container& state, QUuid& arrow_start){
    if(arrow_start.isNull()){
        return false;
    }

    const auto selected_array = state.getSelectedNodes();
    if (selected_array.size() == 1 && selected_array.front()->getId() == arrow_start){
        return false;
    }

    arrow_start = QUuid{};
    return true;
}

std::unique_ptr<Command> createArrowCommand(Container& state, Tools current_tool, const QUuid& end_id, QUuid& arrow_start){
    if(!isArrowTool(current_tool) || end_id == arrow_start){
        return {};
    }
    const Object* end_object = StateIndex(state.getContainer()).find(end_id);
    if (!end_object || end_object->getArrowPoints()){
        return {};
    }
    if (arrow_start.isNull()){
        arrow_start = end_id;
        return std::make_unique<Select>(state, std::vector<QUuid>{end_id});
    }

    const QUuid start = arrow_start;
    arrow_start = QUuid{};
    return std::make_unique<CreateArrow>(state, start, end_id, current_tool==Tools::BidirectionArrow);
}

std::unique_ptr<Command> createMouseCommand(Container& state, const Factory& factory, Tools current_tool, const QPointF& current_point, Qt::KeyboardModifiers modifiers, const QRectF& borders, QUuid& arrow_start){
    if (isArrowTool(current_tool)){
        const Object* end_object = state.getClickedObjects(current_point, false);
        if (!end_object){
            return {};
        }
        return createArrowCommand(state, current_tool, end_object->getId(), arrow_start);
    }

    if(current_tool != Tools::Choose){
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
        if ((*i)->getSelect() && !(*i)->getArrowPoints()){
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
    for (const auto& key_c: keys){
        if (key_c.key == key){
            const int step = modifiers.testFlag(Qt::ShiftModifier)? 10: 1;
            const auto create = modifiers.testFlag(Qt::ControlModifier)? key_c.control_key: key_c.normal_key;
            return create(state, key_c.direction*step, borders);
        }
    }
    return {};
}

std::unique_ptr<Command> createSetBordersCommand(Container& state, const QRectF& borders){
    return std::make_unique<SetBorders>(state, borders);
}
