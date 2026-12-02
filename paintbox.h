#pragma once
#include "tools.h"
#include <QWidget>
#include <QRectF>

class History;
class Container;
class Factory;

class PaintBox: public QWidget{
    Q_OBJECT
private:
    void updateStateBorders();

    Container& state;
    const Factory& factory;
    History& command_history;
    Tools current_tool = Tools::Choose;
    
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

    QRectF getBorders() const;
};

