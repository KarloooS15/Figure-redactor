#pragma once
#include <memory>
#include <vector>

class Factory;
class Object;
class QTextStream;

namespace StateBuffer{
    void write(QTextStream& stream, const std::vector<Object*>& write_objects);
    bool read(QTextStream& stream, const Factory& factory, std::vector<std::unique_ptr<Object>>& read_objects);
}
