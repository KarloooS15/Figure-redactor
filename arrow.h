#pragma once
#include "movecollector.h"
#include "objects.h"
#include <QPainterPath>

class Arrow: public Object, public MovedObserver{
    Q_OBJECT
    Q_PROPERTY(bool bidirection READ getBidirection WRITE setBidirection)
    Q_PROPERTY(QString start READ getStartName)
    Q_PROPERTY(QString end READ getEndName)
    Q_CLASSINFO("bidirection", "Двунаправленность")
    Q_CLASSINFO("start", "Начало")
    Q_CLASSINFO("end", "Конец")

private:
    bool getBidirection() const{ 
        return bidirection_flag; 
    }
    void setBidirection(bool new_bidirection_flag){ 
        bidirection_flag = new_bidirection_flag; 
    }
    QString getStartName() const{ 
        return start_name; 
    }
    QString getEndName() const{ 
        return end_name; 
    }

    ArrowPoints arrow_points;
    bool bidirection_flag = false;
    QPainterPath line;
    QPainterPath head;
    QString start_name;
    QString end_name;

public:
    Arrow();
    Arrow(const QUuid& start_id, const QUuid& end_id, bool bidirection);
    QString getType() const override{ 
        return QStringLiteral("Arrow"); 
    }
    QString getName() const override;
    const ArrowPoints* getArrowPoints() const override{ 
        return &arrow_points; 
    }
    void setArrowPoints(const ArrowPoints& new_arrow_points) override{ 
        arrow_points = new_arrow_points; 
    }
    std::unique_ptr<Object> duplicateArrowPoints(const ArrowPoints& duplicated_arrow_points) const override;

    void subscribe_to_move_collector(MoveCollector& move_collectro) const override;
    void objectMove(const Object& source_object, MoveCollector& move_collector) const override;
    void updateFromState(const StateIndex& index_array) override;
    void draw(QPainter& painter) const override;
    void drawSelect(QPainter& painter) const override;
    bool contain(const QPointF& point) const override;

    void save(QTextStream& stream) const override;
    bool load(QTextStream& stream, const Factory& factory) override;
};
