#include "scenetree.h"
#include "commands/commandhistory.h"
#include "commands/selectioncommand.h"
#include "container.h"
#include "objects.h"
#include <QItemSelectionModel>
#include <QScopedValueRollback>

SceneTree::SceneTree(Container& scene, CommandHistory& history, QWidget* parent)
    : QTreeView(parent), scene(scene), history(history){
    setObjectName(QStringLiteral("sceneTree"));
    setModel(&items);
    items.setHorizontalHeaderLabels({QStringLiteral("Объект")});
    setSelectionMode(QAbstractItemView::ExtendedSelection);
    setEditTriggers(QAbstractItemView::NoEditTriggers);
    setUniformRowHeights(true);
    connect(selectionModel(), &QItemSelectionModel::selectionChanged, this, &SceneTree::applyTreeSelection);
    connect(this, &QTreeView::clicked, this, [this](const QModelIndex& row){
        if (selectionMode() == QAbstractItemView::NoSelection){
            emit arrowEndpointPicked(row.data(Qt::UserRole).toUuid());
        }
    });

    scene.subscribe(*this);
    sceneUpdated(scene);
}

SceneTree::~SceneTree(){
    scene.unsubscribe(*this);
    disconnect(selectionModel(), nullptr, this, nullptr);
    setModel(nullptr);
}

void SceneTree::setArrowPicking(bool enabled){
    setSelectionMode(enabled ? QAbstractItemView::NoSelection : QAbstractItemView::ExtendedSelection);
}

void SceneTree::collectNodes(const Object& object, const QUuid& parent, std::vector<Node>& nodes){
    nodes.push_back({object.id(), parent});
    for (const Object* child : object.members()){
        collectNodes(*child, object.id(), nodes);
    }
}

void SceneTree::addNode(const Object& object, QStandardItem& parent, const QHash<QUuid, bool>& expansion){
    auto* item = new QStandardItem(object.displayName());
    item->setData(object.id(), Qt::UserRole);
    parent.appendRow(item);
    rows.insert(object.id(), item);
    for (const Object* child : object.members()){
        addNode(*child, *item, expansion);
    }
    if (item->hasChildren()){
        setExpanded(item->index(), expansion.value(object.id(), true));
    }
}

void SceneTree::updateLabels(const Object& object){
    QStandardItem* item = rows.value(object.id());
    const QString name = object.displayName();
    if (item->text() != name){
        item->setText(name);
    }
    for (const Object* child : object.members()){
        updateLabels(*child);
    }
}

void SceneTree::sceneUpdated(const Container&){
    const QScopedValueRollback<bool> guard(synchronizing, true);
    std::vector<Node> newStructure;
    for (const Object* object : scene.getContainer()){
        collectNodes(*object, {}, newStructure);
    }
    if (structure != newStructure){
        QHash<QUuid, bool> expansion;
        for (auto it = rows.cbegin(); it != rows.cend(); ++it){
            if (it.value()->hasChildren()){
                expansion.insert(it.key(), isExpanded(it.value()->index()));
            }
        }
        items.removeRows(0, items.rowCount());
        rows.clear();
        for (const Object* object : scene.getContainer()){
            addNode(*object, *items.invisibleRootItem(), expansion);
        }
        structure = std::move(newStructure);
    } else {
        for (const Object* object : scene.getContainer()){
            updateLabels(*object);
        }
    }
    showSceneSelection();
}

void SceneTree::showSceneSelection(){
    const QScopedValueRollback<bool> guard(synchronizing, true);
    const auto selected = scene.getSelectedNodes();
    QItemSelection selection;
    for (const Object* object : selected){
        const QModelIndex index = rows.value(object->id())->index();
        selection.select(index, index);
    }
    selectionModel()->select(selection, QItemSelectionModel::ClearAndSelect);
    if (selected.size() == 1){
        const QModelIndex index = rows.value(selected.front()->id())->index();
        selectionModel()->setCurrentIndex(index, QItemSelectionModel::NoUpdate);
    }
}

void SceneTree::applyTreeSelection(){
    if (synchronizing || selectionMode() == QAbstractItemView::NoSelection){
        return;
    }
    std::vector<QUuid> selected;
    for (const QModelIndex& row : selectionModel()->selectedRows()){
        selected.push_back(row.data(Qt::UserRole).toUuid());
    }
    history.execute(std::make_unique<SelectionCommand>(scene, std::move(selected)));
    showSceneSelection();
}
