#include "paintbox.h"
#include "createcommand.h"
#include "commands/command.h"
#include "commands/history.h"
#include "container.h"
#include "objects.h"
#include <QKeyEvent>
#include <QMouseEvent>
#include <QPainter>
#include <QPalette>
#include <QPen>

PaintBox::PaintBox(Container& state, const Factory& factory, History& command_history, QWidget* parent):
    state(state), factory(factory), command_history(command_history), QWidget(parent){
    setFocusPolicy(Qt::StrongFocus);
    setMinimumSize(900, 500);
    setAutoFillBackground(true);
    QPalette p = palette();
    p.setColor(QPalette::Window, Qt::white);
    setPalette(p);
    connect(&command_history, &History::stateChanged, this, [this]{ update(); });
    connect(&command_history, &History::stateUnexecute, this, &PaintBox::updateStateBorders);
}

void PaintBox::setTool(Tools new_tool){
    command_history.finishMouseCommand();
    current_tool = new_tool;
}

QRectF PaintBox::getBorders() const{
    return QRectF(rect());
}

void PaintBox::updateStateBorders(){
    command_history.execute(createSetBordersCommand(state, getBorders()));
}

void PaintBox::paintEvent(QPaintEvent*){
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    for (Object* obj: state.getContainer()){
        obj->draw(painter);
        obj->drawSelect(painter);
    }
    painter.setPen(QPen(QColor()));
    painter.setBrush(Qt::NoBrush);
    painter.drawRect(rect().adjusted(0, 0, -1, -1));
}

void PaintBox::mousePressEvent(QMouseEvent* event){
    if (event->button() != Qt::LeftButton){
        QWidget::mousePressEvent(event);
        return;
    }
    setFocus();
    command_history.execute(createMouseCommand(state, factory, current_tool, event->position(), event->modifiers(), getBorders()));
    event->accept();
}

void PaintBox::mouseMoveEvent(QMouseEvent* event){
    if (event->buttons().testFlag(Qt::LeftButton) && command_history.updateMouseCommand(event->position())){
        event->accept();
    } else{
        QWidget::mouseMoveEvent(event);
    }
}

void PaintBox::mouseReleaseEvent(QMouseEvent* event){
    if (event->button() == Qt::LeftButton){
        command_history.updateMouseCommand(event->position());
        command_history.finishMouseCommand();
        event->accept();
    } else {
        QWidget::mouseReleaseEvent(event);
    }
}

void PaintBox::keyPressEvent(QKeyEvent* event){
    if (command_history.execute(createKeyCommand(state, event->key(), event->modifiers(), getBorders()))){
        event->accept();
    } else{
        QWidget::keyPressEvent(event);
    }
}

void PaintBox::focusOutEvent(QFocusEvent* event){
    command_history.finishMouseCommand();
    QWidget::focusOutEvent(event);
}

void PaintBox::resizeEvent(QResizeEvent* event){
    QWidget::resizeEvent(event);
    updateStateBorders();
}
