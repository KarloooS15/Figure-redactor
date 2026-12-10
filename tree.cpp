#include "tree.h"
#include "commands/history.h"
#include "commands/select.h"
#include "container.h"
#include "objects.h"
#include <QItemSelectionModel>
#include <QScopedValueRollback>

Tree::Tree(Container& state, History& command_history, QWidget* parent):
    QTreeView(parent), state(state), command_history(command_history){
        setObjectName(QStringLiteral("state_tree"));
        setModel(&items_model);
        items_model.setHorizontalHeaderLabels({QStringLiteral("Объект")});
        setSelectionMode(QAbstractItemView::ExtendedSelection);
        setUniformRowHeights(true);
        connect(selectionModel(), &QItemSelectionModel::selectionChanged, this, &Tree::applySelection);
        connect(this, &QTreeView::clicked, this, [this](const QModelIndex& row){
            if (selectionMode() == QAbstractItemView::NoSelection){
                emit arrowPointClicked(row.data(Qt::UserRole).toUuid());
            }
        });
        state.subscribe(*this);
        stateUpdated(state); 
    }

Tree::~Tree(){
    state.unsubscribe(*this);
    disconnect(selectionModel(), nullptr, this, nullptr);
    setModel(nullptr);
}

void Tree::setArrowPointClicked(bool new_flag){
    setSelectionMode(new_flag? QAbstractItemView::NoSelection: QAbstractItemView::ExtendedSelection);
}

void Tree::collectNodes(const Object& object, const QUuid& parent_id, std::vector<tree_node>& collected_nodes){
    collected_nodes.push_back({object.getId(), parent_id});
    for (const Object* children: object.getChildrens()){
        collectNodes(*children, object.getId(), collected_nodes);
    }
}

void Tree::addNode(const Object& new_object, QStandardItem& parent_object, const QHash<QUuid, bool>& opened_groups){
    auto* new_item = new QStandardItem(new_object.getName());
    new_item->setData(new_object.getId(), Qt::UserRole);
    parent_object.appendRow(new_item);
    tree_nodes_index_array.insert(new_object.getId(), new_item);
    for (const Object* children: new_object.getChildrens()){
        addNode(*children, *new_item, opened_groups);
    }
    if (new_item->hasChildren()){
        setExpanded(new_item->index(), opened_groups.value(new_object.getId(), true));
    }
}

void Tree::updateLabels(const Object& current_object){
    QStandardItem* current_item = tree_nodes_index_array.value(current_object.getId());
    const QString object_name = current_object.getName();
    if (current_item->text() != object_name){
        current_item->setText(object_name);
    }
    for(const Object* children: current_object.getChildrens()){
        updateLabels(*children);
    }
}

void Tree::stateUpdated(const Container&){
    const QScopedValueRollback<bool> update_block(synhron_flag, true);
    std::vector<tree_node> new_tree_structure;
    for (const Object* object: state.getContainer()){
        collectNodes(*object, {}, new_tree_structure);
    }
    if (tree_structure != new_tree_structure){
        QHash<QUuid, bool> opened_groups;
        for(auto it = tree_nodes_index_array.cbegin(); it != tree_nodes_index_array.cend(); ++it){
            if(it.value()->hasChildren()){
                opened_groups.insert(it.key(), isExpanded(it.value()->index()));
            }
        }
        items_model.removeRows(0, items_model.rowCount());
        tree_nodes_index_array.clear();
        
        for(const Object* object: state.getContainer()){
            addNode(*object, *items_model.invisibleRootItem(), opened_groups);
        }
        tree_structure = std::move(new_tree_structure);
    } else{
        for(const Object* object: state.getContainer()){
            updateLabels(*object);
        }
    }
    showStateSelect();
}

void Tree::showStateSelect(){
    const QScopedValueRollback<bool> update_block(synhron_flag, true);
    const auto selected_nodes_array = state.getSelectedNodes();
    QItemSelection selection;
    for (const Object* selected_node: selected_nodes_array){
        const QModelIndex node_index = tree_nodes_index_array.value(selected_node->getId())->index();
        selection.select(node_index, node_index);
    }
    selectionModel()->select(selection, QItemSelectionModel::ClearAndSelect);
    if (selected_nodes_array.size() == 1){
        const QModelIndex index = tree_nodes_index_array.value(selected_nodes_array.front()->getId())->index();
        selectionModel()->setCurrentIndex(index, QItemSelectionModel::NoUpdate);
    }
}

void Tree::applySelection(){
    if (synhron_flag || selectionMode() == QAbstractItemView::NoSelection){
        return;
    }
    std::vector<QUuid> selected_array;
    for(const QModelIndex& row: selectionModel()->selectedRows()){
        selected_array.push_back(row.data(Qt::UserRole).toUuid());
    }
    command_history.execute(std::make_unique<Select>(state, std::move(selected_array)));
}
