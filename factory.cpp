#include "factory.h"

Object* Factory::readObject(QTextStream& stream) const{
    const QString code = stream.readLine().trimmed();
    Object* object = createObject(code);
    if (!object || !object->load(stream, *this)){
        delete object;
        return nullptr;
    }
    return object;
}
