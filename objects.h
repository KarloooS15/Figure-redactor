#pragma once
#include <QColor>
#include <QObject>
#include <QUuid>
#include <QPointF>
#include <QRectF>
#include <QString>
#include <QTextStream>
#include <vector>
#include <memory>

class QPainter;
class Factory;
class MoveCollector;
class StateIndex;

struct ArrowPoints{
    QUuid start;
    QUuid end;
};

enum class ResizePoint{
    None, North, NorthEast, East, SouthEast, South, SouthWest, West, NorthWest
};

class Object: public QObject{
    Q_OBJECT
    Q_PROPERTY(QString type READ getName)
    Q_PROPERTY(QColor color READ getColor WRITE setColor)
    Q_CLASSINFO("type", "Тип")
    Q_CLASSINFO("color", "Цвет")

private:
    QUuid object_id = QUuid::createUuid();
protected:
    void saveCode(QTextStream& stream) const;
    bool borderCrossed(const QRectF& size, const QRectF& borders) const;
    virtual QRectF getResizedObject(int d_width, int d_height) const;

    QRectF size;
    QColor color;
    bool flag_select = false;
public:
    static constexpr int minimum_size = 5;
    static constexpr Qt::GlobalColor select_color = Qt::yellow;

    Object(const QRectF& size = {}, const QColor& color = Qt::black);
    virtual ~Object() = default;

    virtual void draw(QPainter& painter) const = 0;
    virtual void collectObjects(std::vector<Object*>& collected_objects);
    virtual QString getType() const = 0;
    virtual void save(QTextStream& stream) const = 0;
    virtual bool load(QTextStream& stream, const Factory& factory) = 0;
    virtual void drawSelect(QPainter& painter) const;
    virtual QString getName() const{ 
        return getType(); 
    }
    virtual const std::vector<Object*>& getChildrens() const;
    virtual const ArrowPoints* getArrowPoints() const{ 
        return nullptr; 
    }
    virtual void setArrowPoints(const ArrowPoints&){}
    virtual std::unique_ptr<Object> duplicateArrowPoints(const ArrowPoints&) const{ 
        return {}; 
    }
    virtual void subscribe_to_move_collector(MoveCollector&) const{}
    virtual void updateFromState(const StateIndex&){}

    const QUuid& getId() const{ 
        return object_id; 
    }
    void setId(const QUuid& new_id){ 
        object_id = new_id; 
    }
    QRectF getSize() const{
        return size;
    }
    virtual bool contain(const QPointF& point) const{
        return size.contains(point);
    }
    virtual void setSize(const QRectF& new_size){
        size = new_size;
    }
    bool canMove(const QPointF& d, const QRectF& borders) const;
    virtual bool move(int d_width, int d_height, const QRectF& borders);
    virtual bool resize(int d_width, int d_height, const QRectF& borders);
    virtual bool canResize(int d_width, int d_height, const QRectF& borders) const;
    virtual bool pointResize(ResizePoint point, const QPointF& d, const QRectF& borders);
    virtual bool haveConstraint() const{
        return false;
    }

    virtual QColor getColor() const{
        return color;
    }
    virtual void setColor(const QColor& new_color){
        color = new_color;
    }

    bool getSelect() const{
        return flag_select;
    }
    void setSelect(bool select){
        flag_select = select;
    }
};
