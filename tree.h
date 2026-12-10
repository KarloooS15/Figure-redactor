#pragma once
#include "observer.h"
#include <QHash>
#include <QStandardItemModel>
#include <QTreeView>
#include <QUuid>
#include <vector>

class History;
class Object;

class Tree: public QTreeView, public Observer{
    Q_OBJECT

private:
    struct tree_node{
        QUuid node_id;
        QUuid parent_id;
        bool operator==(const tree_node& other_node) const{
            return node_id == other_node.node_id && parent_id == other_node.parent_id;
        }
    };

    void collectNodes(const Object& object, const QUuid& parent_id, std::vector<tree_node>& collected_nodes);
    void addNode(const Object& new_object, QStandardItem& parent_object, const QHash<QUuid, bool>& opened_groups);
    void updateLabels(const Object& current_object);
    void showStateSelect();
    void applySelection();
    Container& state;
    History& command_history;
    QStandardItemModel items_model;
    std::vector<tree_node> tree_structure;
    QHash<QUuid, QStandardItem*> tree_nodes_index_array;
    bool synhron_flag = false;

signals:
    void arrowPointClicked(const QUuid& clicked_id);

public:
    Tree(Container& state, History& command_history, QWidget* parent = nullptr);
    ~Tree() override;
    void stateUpdated(const Container& new_state) override;
    void setArrowPointClicked(bool new_rule);

};