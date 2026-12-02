#pragma once
#include <QRectF>
#include <vector>

class Object;

class SizeCollector{
private:
    struct object_size{
        Object* object;
        QRectF size;
    };
    std::vector<object_size> collected_sizes;

public:
    void collect(Object& object);
    bool haveChange() const;
    void unexecute() const;
};
