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
    struct node{
        QUuid node_id;
        QUuid parent_id;
        bool operator==(const node& other_node) const{ 
            return (node_id == other_node.node_id && parent_id == other_node.parent_id); 
        }
    };

    void collectNodes(const Object& object, const QUuid& parent_id, std::vector<node>& nodes);
    void addNode(const Object& object, QStandardItem& parent, const QHash<QUuid, bool>& expansion);
    void updateLabels(const Object& object);
    void showSceneSelection();
    void applyTreeSelection();

    Container& scene;
    CommandHistory& history;
    QStandardItemModel items;
    std::vector<Node> structure;
    QHash<QUuid, QStandardItem*> rows;
    bool synchronizing = false;

public:
    SceneTree(Container& scene, CommandHistory& history, QWidget* parent = nullptr);
    ~SceneTree() override;
    void sceneUpdated(const Container& scene) override;
    void setArrowPicking(bool enabled);

signals:
    void arrowEndpointPicked(const QUuid& id);

private:
    struct Node {
        QUuid id;
        QUuid parent;
        bool operator==(const Node& other) const { return id == other.id && parent == other.parent; }
    };

    void collectNodes(const Object& object, const QUuid& parent, std::vector<Node>& nodes);
    void addNode(const Object& object, QStandardItem& parent, const QHash<QUuid, bool>& expansion);
    void updateLabels(const Object& object);
    void showSceneSelection();
    void applyTreeSelection();

    Container& scene;
    CommandHistory& history;
    QStandardItemModel items;
    std::vector<Node> structure;
    QHash<QUuid, QStandardItem*> rows;
    bool synchronizing = false;
};