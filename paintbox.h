#pragma once
#include "tools.h"
#include <QWidget>
#include <QRectF>
#include <QUuid>

class History;
class Container;
class Factory;

class PaintBox: public QWidget{
    Q_OBJECT
private:
    void updateStateBorders();
    void updateArrowMessage();

    Container& state;
    const Factory& factory;
    History& command_history;
    Tools current_tool = Tools::Choose;
    QUuid arrow_start;
    
signals:
    void arrowToolChanged(bool arrow_tool_flag);
    void arrowMessageChanged(const QString& new_message);

protected:
    void paintEvent(QPaintEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
    void keyPressEvent(QKeyEvent* event) override;
    void focusOutEvent(QFocusEvent* event) override;
    void resizeEvent(QResizeEvent* event) override;
public:
    PaintBox(Container& state, const Factory& factory, History& command_history, QWidget* parent = nullptr);

    void setTool(Tools new_tool);
    Tools getTool() const{
        return current_tool;
    }
    void createArrowWithEnd(const QUuid& end_id);
    QRectF getBorders() const;
};

