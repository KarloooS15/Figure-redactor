#include "factory.h"
#include <cmath>
#include <memory>

Object* Factory::readObject(QTextStream& stream) const{
    const QString code = stream.readLine().trimmed();
    std::unique_ptr<Object> object(createObject(code));
    if (!object || !object->load(stream, *this)){
        return nullptr;
    }
    const QRectF borders = object->getSize();
    if (borders.left() < 0 || borders.top() < 0 || !std::isfinite(borders.right()) || !std::isfinite(borders.bottom())){
        return nullptr;
    }
    return object.release();
}
