#include "arrow.h"
#include <QPainter>
#include <QPainterPathStroker>
#include <cmath>

namespace{
QPointF getBorderPoint(const QRectF& size, const QPointF& direction_point){
    const QPointF direction = direction_point - size.center();
    const qreal dist_to_borders_w = qMax<qreal>(size.width()/2, 1);
    const qreal dist_to_borders_h = qMax<qreal>(size.height()/2, 1);
    const qreal k = qMax(qAbs(direction.x())/dist_to_borders_w, qAbs(direction.y())/dist_to_borders_h);
    return k>0 ? size.center() + direction/k : size.center();
}

void addHead(QPainterPath& head, const QPointF& head_point, const QPointF& direction_vector){
    const qreal lenght = std::hypot(direction_vector.x(), direction_vector.y());
    if (lenght <= 0){
        return;
    }
    const QPointF direction = direction_vector/lenght;
    const QPointF side(-direction.y(), direction.x());
    const QPointF head_base = head_point - direction * 11;
    head.moveTo(head_point);
    head.lineTo(head_base + side*4);
    head.lineTo(head_base - side*4);
    head.closeSubpath();
}
}

Arrow::Arrow(): 
    Object({}, QColor(41, 90, 156)){}

Arrow::Arrow(const QUuid& start_id, const QUuid& end_id, bool bidirection):
    Arrow(){
    arrow_points = {start_id, end_id};
    bidirection_flag = bidirection;
}

QString Arrow::getName() const{
    return bidirection_flag? QStringLiteral("Двунаправленная стрелка"): QStringLiteral("Стрелка");
}

std::unique_ptr<Object> Arrow::duplicateArrowPoints(const ArrowPoints& duplicated_arrow_points) const{
    auto new_arrow = std::make_unique<Arrow>(duplicated_arrow_points.start, duplicated_arrow_points.end, bidirection_flag);
    new_arrow->setColor(getColor());
    new_arrow->setSelect(getSelect());
    return new_arrow;
}

void Arrow::subscribe_to_move_collector(MoveCollector& move_collector) const{
    move_collector.subscribe(arrow_points.start, *this);
    if (bidirection_flag){
        move_collector.subscribe(arrow_points.end, *this);
    }
}

void Arrow::objectMove(const Object& source_object, MoveCollector& move_collector) const{
    move_collector.include(source_object.getId() == arrow_points.start? arrow_points.end: arrow_points.start);
}

void Arrow::updateFromState(const StateIndex& index_array){
    line = {};
    head = {};
    size = {};
    const Object* start = index_array.find(arrow_points.start);
    const Object* end = index_array.find(arrow_points.end);
    if (!start || !end){
        start_name.clear();
        end_name.clear();
        return;
    }
    start_name = start->getName();
    end_name = end->getName();
    const QRectF first_size = start->getSize();
    const QRectF second_size = end->getSize();
    QPointF start_border_point = getBorderPoint(first_size, second_size.center());
    QPointF end_border_point = getBorderPoint(second_size, first_size.center());
    QPointF start_direction = start_border_point-end_border_point;
    QPointF end_direction = end_border_point-start_border_point;

    if (first_size.intersects(second_size) || std::hypot(end_direction.x(), end_direction.y()) < 24){
        const QRectF united_size = first_size.united(second_size);
        const QPointF control_left_point(united_size.left() - 24, united_size.top() - 24);
        const QPointF control_right_point(united_size.right() + 24, united_size.top() - 24);
        start_border_point = getBorderPoint(first_size, control_left_point);
        end_border_point = getBorderPoint(second_size, control_right_point);
        start_direction = start_border_point - control_left_point;
        end_direction = end_border_point - control_right_point;
        line.moveTo(start_border_point);
        line.cubicTo(control_left_point, control_right_point, end_border_point);
    } else {
        line.moveTo(start_border_point);
        line.lineTo(end_border_point);
    }

    addHead(head, end_border_point, end_direction);
    if (bidirection_flag){
        addHead(head, start_border_point, start_direction);
    }
    size = line.boundingRect().united(head.boundingRect());
}

void Arrow::draw(QPainter& painter) const{
    painter.save();
    painter.setPen(QPen(color, 2, Qt::SolidLine, Qt::RoundCap));
    painter.drawPath(line);
    painter.fillPath(head, color);
    painter.restore();
}

void Arrow::drawSelect(QPainter& painter) const{
    if (getSelect()){
        painter.save();
        painter.setPen(QPen(select_color, 6, Qt::SolidLine, Qt::RoundCap));
        painter.drawPath(line);
        painter.restore();
        draw(painter);
    }
}

bool Arrow::contain(const QPointF& point) const{
    QPainterPathStroker stroker;
    stroker.setWidth(10);
    return head.contains(point) || stroker.createStroke(line).contains(point);
}

void Arrow::save(QTextStream& stream) const{
    saveCode(stream);
    stream << arrow_points.start.toString(QUuid::WithoutBraces) << ' ' << arrow_points.end.toString(QUuid::WithoutBraces) << ' ' << (bidirection_flag? 1 : 0) << ' ' << color.name(QColor::HexArgb) << '\n';
}

bool Arrow::load(QTextStream& stream, const Factory&){
    const auto data = stream.readLine().simplified().split(' ');
    if (data.size()!= 4 || (data[2] != "0" && data[2] != "1")){
        return false;
    }
    arrow_points = {QUuid(data[0]), QUuid(data[1])};
    bidirection_flag = (data[2] == "1");
    color = QColor(data[3]);
    return !arrow_points.start.isNull() && !arrow_points.end.isNull() && arrow_points.start != arrow_points.end && color.isValid();
}
