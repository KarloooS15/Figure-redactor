#include "factory.h"
#include <cmath>
#include <memory>

Object* Factory::readObject(QTextStream& stream) const{
    const auto code = stream.readLine().simplified().split(' ');
    if (code.isEmpty() || code.size() > 2){
        return nullptr;
    }
    std::unique_ptr<Object> object(createObject(code.front()));
    if (!object || !object->load(stream, *this)){
        return nullptr;
    }
    if (code.size() == 2){
        const QUuid id(code[1]);
        if (id.isNull()){
            return nullptr;
        }
        object->setId(id);
    } else if (object->getArrowPoints()){
        return nullptr;
    }
    const QRectF object_size = object->getSize();
    if (object_size.left() < 0 || object_size.top() < 0 || !std::isfinite(object_size.right()) || !std::isfinite(object_size.bottom())){
        return nullptr;
    }
    return object.release();
}
