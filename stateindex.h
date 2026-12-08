#pragma once
#include <QHash>
#include <QUuid>
#include <vector>

class Object;

class StateIndex{
private:
    struct Object_root{
        Object* object;
        Object* root;
    };
    void add_root(Object& object, Object& root);
    QHash<QUuid, Object_root> objects_with_roots;
    bool unique_flag = true;

public:
    explicit StateIndex(const std::vector<Object*>& objects);
    Object* find(const QUuid& id) const;
    Object* get_root(const QUuid& id) const;
    bool is_valid() const{
        return unique_flag;
    }
};
