#include "sceneclipboard.h"
#include "container.h"
#include "objects.h"
#include "scenearchive.h"
#include "sceneindex.h"
#include <QClipboard>
#include <QIODevice>
#include <QMimeData>

namespace {
const auto sceneMimeType = QStringLiteral("application/x-figure-redactor-scene");

bool selected(const SceneIndex& index, const QUuid& id){
    const Object* root = index.root(id);
    return root && root->getSelect();
}

QUuid endpointForPaste(const QUuid& id, const QHash<QUuid, QUuid>& newIds, const SceneIndex& scene){
    const auto copied = newIds.constFind(id);
    if (copied != newIds.cend()){
        return copied.value();
    }
    const Object* original = scene.find(id);
    return original && !original->link() ? id : QUuid{};
}
}

bool SceneClipboard::copySelection(const Container& scene, QClipboard& clipboard, bool includeIncidentLinks){
    const SceneIndex index(scene.getContainer());
    std::vector<Object*> copied;
    for (Object* object : scene.getContainer()){
        const LinkEndpoints* link = object->link();
        if (object->getSelect()){
            copied.push_back(object);
        } else if (link){
            const bool source = selected(index, link->source);
            const bool destination = selected(index, link->destination);
            if ((source && destination) || (includeIncidentLinks && (source || destination))){
                copied.push_back(object);
            }
        }
    }
    if (copied.empty()){
        return false;
    }
    QString text;
    QTextStream stream(&text);
    SceneArchive::write(stream, copied);
    stream.flush();
    auto* data = new QMimeData;
    data->setData(sceneMimeType, text.toUtf8());
    data->setText(text);
    clipboard.setMimeData(data);
    return true;
}

std::vector<std::unique_ptr<Object>> SceneClipboard::read(
    const Container& scene, const Factory& factory, const QClipboard& clipboard){
    const QMimeData* data = clipboard.mimeData();
    if (!data || !data->hasFormat(sceneMimeType)){
        return {};
    }
    QString text = QString::fromUtf8(data->data(sceneMimeType));
    QTextStream stream(&text, QIODevice::ReadOnly);
    std::vector<std::unique_ptr<Object>> objects;
    if (!SceneArchive::read(stream, factory, objects)){
        return {};
    }

    QHash<QUuid, QUuid> newIds;
    for (const auto& root : objects){
        std::vector<Object*> members;
        root->collectObjects(members);
        for (Object* member : members){
            const QUuid newId = QUuid::createUuid();
            if (!member->link()){
                newIds.insert(member->id(), newId);
            }
            member->setId(newId);
        }
    }

    const SceneIndex index(scene.getContainer());
    std::vector<std::unique_ptr<Object>> result;
    result.reserve(objects.size());
    for (auto& object : objects){
        if (const auto* link = object->link()){
            const LinkEndpoints endpoints{endpointForPaste(link->source, newIds, index),
                                          endpointForPaste(link->destination, newIds, index)};
            if (endpoints.source.isNull() || endpoints.destination.isNull()){
                continue;
            }
            object->setLink(endpoints);
        }
        result.push_back(std::move(object));
    }
    return result;
}
