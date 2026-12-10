#include "paintbox.h"
#include "createcommand.h"
#include "commands/command.h"
#include "commands/history.h"
#include "container.h"
#include "objects.h"
#include "stateindex.h"
#include <QKeyEvent>
#include <QMouseEvent>
#include <QPainter>
#include <QPalette>
#include <QPen>

PaintBox::PaintBox(Container& state, const Factory& factory, History& command_history, QWidget* parent):
    state(state), factory(factory), command_history(command_history), QWidget(parent){
    setFocusPolicy(Qt::StrongFocus);
    setMinimumSize(900, 500);
    setObjectName(QStringLiteral("paint_box"));
    setAutoFillBackground(true);
    QPalette p = palette();
    p.setColor(QPalette::Window, Qt::white);
    setPalette(p);
    connect(&command_history, &History::stateChanged, this, [this]{
        if (clearArrowStart(this->state, arrow_start)){
            updateArrowMessage();
        }
        update();
    });
    connect(&command_history, &History::stateUnexecute, this, &PaintBox::updateStateBorders);
}

void PaintBox::setTool(Tools new_tool){
    command_history.finishMouseCommand();
    const bool old_arrow_flag = isArrowTool(current_tool);
    current_tool = new_tool;
    arrow_start = QUuid{};
    const bool new_arrow_flag = isArrowTool(current_tool);
    if (old_arrow_flag != new_arrow_flag){
        emit arrowToolChanged(new_arrow_flag);
    }
    if (old_arrow_flag || new_arrow_flag){
        updateArrowMessage();
    }
}

void PaintBox::updateArrowMessage(){
    if (!isArrowTool(current_tool)){
        emit arrowMessageChanged({});
    } else if(arrow_start.isNull()){
        emit arrowMessageChanged(QStringLiteral("Выберите первый объект"));
    } else{
        emit arrowMessageChanged(QStringLiteral("Выберите второй (зависимый) объект)"));
    }
}

void PaintBox::createArrowWithEnd(const QUuid& end_id){
    const QUuid prev_start = arrow_start;
    command_history.execute(createArrowCommand(state, current_tool, end_id, arrow_start));
    if (arrow_start != prev_start){
        updateArrowMessage();
    }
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
    for (const Object* obj: state.getContainer()){
        if(!obj->getArrowPoints()){
            obj->draw(painter);
        }
    }
    for (const Object* arrow_object: state.getContainer()){
        if(arrow_object->getArrowPoints()){
            arrow_object->draw(painter);
        }
        arrow_object->drawSelect(painter);
    }
    const StateIndex index_array(state.getContainer());
    painter.setPen(QPen(QColor(48, 101, 193), 1.5, Qt::DashLine));
    painter.setBrush(Qt::NoBrush);
    for(const Object* selected_node: state.getSelectedNodes()){
        if (index_array.get_root(selected_node->getId()) != selected_node){
            painter.drawRect(selected_node->getSize().adjusted(-2, -2, 2, 2));
        }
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
    const QUuid prev_start = arrow_start;
    command_history.execute(createMouseCommand(state, factory, current_tool, event->position(), event->modifiers(), getBorders(), arrow_start));
    if (arrow_start != prev_start){
        updateArrowMessage();
    }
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
