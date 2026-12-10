#include "clipboard.h"
#include "container.h"
#include "objects.h"
#include "statebuffer.h"
#include "stateindex.h"
#include <QClipboard>
#include <QIODevice>
#include <QMimeData>

namespace{
    const auto state_mime_type = QStringLiteral("application/laba-7-state");
    
    bool getSelectedFlag(const StateIndex& index_array, const QUuid& object_id){
        const Object* root = index_array.get_root(object_id);
        return root && root->getSelect();
    }

    QUuid getArrowPointForPaste(const QUuid point_id, const QHash<QUuid, QUuid>& copied_index_array, const StateIndex& state){
        const auto copied_object = copied_index_array.constFind(point_id);
        if (copied_object != copied_index_array.cend()){
            return copied_object.value();
        }
        const Object* original_object = state.find(point_id);
        return original_object && !original_object->getArrowPoints() ? point_id: QUuid{};
    }
}

bool StateClipboard::copy_to_buffer(const Container& state, QClipboard& clipboard, bool inclide_arrows_flag){
    const StateIndex index_array(state.getContainer());
    std::vector<Object*> copied_objects;
    for (Object* object: state.getContainer()){
        const ArrowPoints* arrow_points = object->getArrowPoints();
        if (object->getSelect()){
            copied_objects.push_back(object);
        } else if (arrow_points){
            const bool start_flag = getSelectedFlag(index_array, arrow_points->start);
            const bool end_flag = getSelectedFlag(index_array, arrow_points->end);
            if ((start_flag && end_flag) || (inclide_arrows_flag && (start_flag || end_flag))){
                copied_objects.push_back(object);
            }
        }
    }

    if(copied_objects.empty()){
        return false;
    }
    QString text;
    QTextStream stream(&text);
    StateBuffer::write(stream, copied_objects);
    stream.flush();
    auto data = new QMimeData;
    data->setData(state_mime_type, text.toUtf8());
    data->setText(text);
    clipboard.setMimeData(data);
    return true;
}

std::vector<std::unique_ptr<Object>> StateClipboard::read_from_buffer(const Container& state, const Factory& factory, const QClipboard& clipboard){
    const QMimeData* data = clipboard.mimeData();
    if (!data || !data->hasFormat(state_mime_type)){
        return {};
    }
    QString text = QString::fromUtf8(data->data(state_mime_type));
    QTextStream stream(&text, QIODevice::ReadOnly);
    std::vector<std::unique_ptr<Object>> readed_objects;
    if (!StateBuffer::read(stream, factory, readed_objects)){
        return {};
    }

    QHash<QUuid, QUuid> readed_index_array;
    for (const auto& root: readed_objects){
        std::vector<Object*> childrens;
        root->collectObjects(childrens);
        for (Object* children: childrens){
            const QUuid new_index = QUuid::createUuid();
            if (!children->getArrowPoints()){
                readed_index_array.insert(children->getId(), new_index);
            }
            children->setId(new_index);
        }
    }

    const StateIndex index_array(state.getContainer());
    std::vector<std::unique_ptr<Object>> result_objects;
    result_objects.reserve(readed_objects.size());
    for (auto& readed_object: readed_objects){
        if (const auto* arrow_points_flag = readed_object->getArrowPoints()){
            const ArrowPoints arrow_points{getArrowPointForPaste(arrow_points_flag->start, readed_index_array, index_array),
                getArrowPointForPaste(arrow_points_flag->end, readed_index_array, index_array)};
            if (arrow_points.start.isNull() || arrow_points.end.isNull()){
                continue;
            }
            readed_object->setArrowPoints(arrow_points);
        }
        result_objects.push_back(std::move(readed_object));
    }
    return result_objects;
}
