#pragma once
#include <memory>
#include <vector>

class Container;
class Factory;
class Object;
class QClipboard;

namespace StateClipboard{
    bool copy_to_buffer(const Container& state, QClipboard& clipboard, bool include_arrows_flag);
    std::vector<std::unique_ptr<Object>> read_from_buffer(const Container& state, const Factory& factory, const QClipboard& clipboard);
}