#include "statebuffer.h"
#include "factory.h"
#include "stateindex.h"
#include <limits>

void StateBuffer::write(QTextStream& stream, const std::vector<Object*>& write_objects){
    stream.setRealNumberPrecision(std::numeric_limits<double>::max_digits10);
    stream << "Laba_7\n" << write_objects.size() << '\n';
    for (const Object* object : write_objects){
        object->save(stream);
    }
}

bool StateBuffer::read(QTextStream& stream, const Factory& factory, std::vector<std::unique_ptr<Object>>& read_objects){
    const QString header = stream.readLine().trimmed();
    if (header != "Laba_7"){
        return false;
    }
    bool flag = false;
    const int objects_count = stream.readLine().trimmed().toInt(&flag);
    if (!flag || objects_count < 0){
        return false;
    }

    std::vector<std::unique_ptr<Object>> loaded_objects;
    std::vector<Object*> roots;
    loaded_objects.reserve(qMin(objects_count, 1024));
    roots.reserve(qMin(objects_count, 1024));
    for (int i = 0; i < objects_count; ++i){
        std::unique_ptr<Object> loaded_object(factory.readObject(stream));
        if (!loaded_object){
            return false;
        }
        roots.push_back(loaded_object.get());
        loaded_objects.push_back(std::move(loaded_object));
    }
    if (!stream.readAll().trimmed().isEmpty() || !StateIndex(roots).is_valid()){
        return false;
    }
    read_objects = std::move(loaded_objects);
    return true;
}
