#include "paste.h"
#include "container.h"
#include "objects.h"
#include "clipboard.h"

namespace{
    QPointF getPointToPaste(const std::vector<std::unique_ptr<Object>>& pasted_objects, const QRectF& widget_borders){
        QRectF united_size;
        bool first_flag = true;
        for (const auto& pasted_object: pasted_objects){
            if (!pasted_object->getArrowPoints()){
                united_size = first_flag? pasted_object->getSize(): united_size.united(pasted_object->getSize());
                first_flag = false;
            }
        }
        if (first_flag){
            return {};
        }
        constexpr qreal reserve = 20;
        return {qMax(widget_borders.left() - united_size.left(), qMin(reserve, widget_borders.right() - united_size.right())),
            qMax(widget_borders.top() - united_size.top(), qMin(reserve, widget_borders.bottom() - united_size.bottom()))};
    }
}

Paste::Paste(Container& state, const Factory& factory, const QClipboard& clipboard, const QRectF& borders):
    state(state), factory(factory), clipboard(clipboard), borders(borders), select_collector(state){}

QString Paste::getCommandName() const{
    return QStringLiteral("Вставка");
}    

bool Paste::execute(){
    auto readed_objects = StateClipboard::read_from_buffer(state, factory, clipboard);
    if (readed_objects.empty()){
        return false;
    }
    const QPointF paste_point = getPointToPaste(readed_objects, borders);
    select_collector.collect();
    state.deleteSelection();
    first_position = state.getContainer().size();
    for (auto& readed_object: readed_objects){
        if (!readed_object->getArrowPoints()){
            readed_object->setSize(readed_object->getSize().translated(paste_point));
        }
        readed_object->setSelect(true);
        state.addObject(readed_object.get(), borders);
        readed_object.release();
    }
    return true;
}

void Paste::unexecute(){
    while(state.getContainer().size() > first_position){
        state.getObject(state.getContainer().size() - 1);
    }
    select_collector.unexecute();
}
