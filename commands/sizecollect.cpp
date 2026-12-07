#include "sizecollect.h"
#include "objects.h"
#include <algorithm>

void SizeCollector::collect(Object& object){
    std::vector<Object*> object_sizes;
    object.collectObjects(object_sizes);
    for (Object* obj: object_sizes){
        collected_sizes.push_back({obj, obj->getSize()});
    }
}

bool SizeCollector::haveChange() const{
    for (const object_size& obj_size: collected_sizes){
        const QRectF current_size = obj_size.object->getSize();
        if (obj_size.size.x() != current_size.x() || obj_size.size.y() != current_size.y() || obj_size.size.width() != current_size.width() || obj_size.size.height() != current_size.height()){
            return true;
        }
    }
    return false;
}

void SizeCollector::unexecute() const{
    for (const auto& obj: collected_sizes){
        obj.object->Object::setSize(obj.size);
    }
}
